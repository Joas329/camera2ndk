/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#define G_LOG_DOMAIN "camera2ndk"

#include "private.h"

#include <drm/drm_fourcc.h>
#include <glib.h>
#include <linux/magic.h>
#include <pthread.h>
#include <string.h>
#include <sys/vfs.h>

#define MAX_LAYOUTS 8

struct layout {
    AHardwareBuffer_Desc desc;
    uint32_t fourcc;
    uint32_t n_planes;
    camera2_dmabuf_plane_t planes[CAMERA2_DMABUF_MAX_PLANES];
};

static pthread_mutex_t layouts_lock = PTHREAD_MUTEX_INITIALIZER;
static struct layout layouts[MAX_LAYOUTS];
static size_t layout_count;
static size_t layout_next;

static int
find_dmabuf_fd(const native_handle_t *handle)
{
    for (int i = 0; i < handle->numFds; i++) {
        struct statfs fs;

        /* Every dmabuf is on the kernel's dmabuf filesystem. */
        if (fstatfs(handle->data[i], &fs) == 0 && fs.f_type == DMA_BUF_MAGIC)
            return handle->data[i];
    }

    return -1;
}

static bool
same_desc(const AHardwareBuffer_Desc *a,
          const AHardwareBuffer_Desc *b)
{
    return a->width == b->width && a->height == b->height && a->layers == b->layers &&
           a->format == b->format && a->usage == b->usage && a->stride == b->stride;
}

static camera2_status_t
read_layout(AHardwareBuffer *buffer,
            const AHardwareBuffer_Desc *desc,
            struct layout *layout)
{
    AHardwareBuffer_Planes planes;

    if (AHardwareBuffer_lockPlanes(buffer, AHARDWAREBUFFER_USAGE_CPU_READ_RARELY, -1, NULL, &planes) != 0)
        return CAMERA2_ERROR_CANNOT_LOCK_IMAGE;
    
    AHardwareBuffer_unlock(buffer, NULL);

    if (planes.planeCount != 3)
        return CAMERA2_ERROR_UNSUPPORTED;

    /* Only the addresses are compared, the mapping is not read. The Y plane
     * is taken to start the buffer. */
    const uint8_t *y = planes.planes[0].data;
    const uint8_t *u = planes.planes[1].data;
    const uint8_t *v = planes.planes[2].data;

    if (u < y || v < y)
        return CAMERA2_ERROR_UNSUPPORTED;

    layout->desc = *desc;
    layout->planes[0].offset = 0;
    layout->planes[0].stride = planes.planes[0].rowStride;

    if (planes.planes[1].pixelStride == 2 && planes.planes[2].pixelStride == 2 &&
        (v == u + 1 || u == v + 1)) {
        /* U and V interleaved in one plane: NV12, or NV21 with V first. */
        layout->fourcc = u < v ? DRM_FORMAT_NV12 : DRM_FORMAT_NV21;
        layout->n_planes = 2;
        layout->planes[1].offset = (u < v ? u : v) - y;
        layout->planes[1].stride = planes.planes[1].rowStride;
    } else if (planes.planes[1].pixelStride == 1 && planes.planes[2].pixelStride == 1) {
        /* U and V in planes of their own: YU12, or YV12 with V first. */
        bool u_first = u < v;
        layout->fourcc = u_first ? DRM_FORMAT_YUV420 : DRM_FORMAT_YVU420;
        layout->n_planes = 3;
        layout->planes[1].offset = (u_first ? u : v) - y;
        layout->planes[1].stride = planes.planes[u_first ? 1 : 2].rowStride;
        layout->planes[2].offset = (u_first ? v : u) - y;
        layout->planes[2].stride = planes.planes[u_first ? 2 : 1].rowStride;
    } else {
        return CAMERA2_ERROR_UNSUPPORTED;
    }

    g_debug("%ux%u buffers are %.4s with %u planes", desc->width, desc->height, (const char *)&layout->fourcc, layout->n_planes);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_image_get_dmabuf(const camera2_image_t *image,
                         camera2_dmabuf_t *dmabuf)
{
    camera2_status_t status;
    AHardwareBuffer *buffer = NULL;
    AHardwareBuffer_Desc desc = { 0 };

    if (!image || !dmabuf)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    media_status_t media = AImage_getHardwareBuffer(image->ndk, &buffer);
    if (media != AMEDIA_OK)
        return status_from_media(media);

    AHardwareBuffer_describe(buffer, &desc);
    if (desc.format != AHARDWAREBUFFER_FORMAT_Y8Cb8Cr8_420) /* Only YUV_420_888 for now */
        return CAMERA2_ERROR_UNSUPPORTED;

    const native_handle_t *handle = AHardwareBuffer_getNativeHandle(buffer);

    int fd = -1;

    if (handle)
        fd = find_dmabuf_fd(handle);

    if (fd < 0)
        return CAMERA2_ERROR_UNSUPPORTED;

    pthread_mutex_lock(&layouts_lock);

    struct layout *layout = NULL;
    for (size_t i = 0; i < layout_count && !layout; i++)
        if (same_desc(&layouts[i].desc, &desc))
            layout = &layouts[i];

    if (layout) {
        status = CAMERA2_OK;
    } else {
        struct layout found;

        status = read_layout(buffer, &desc, &found);
        if (status == CAMERA2_OK) {
            layout = &layouts[layout_next];
            *layout = found;
            layout_next = (layout_next + 1) % MAX_LAYOUTS;
            if (layout_count < MAX_LAYOUTS)
                layout_count++;
        }
    }

    if (status == CAMERA2_OK) {
        memset(dmabuf, 0, sizeof(*dmabuf));
        dmabuf->fd = fd;
        dmabuf->width = desc.width;
        dmabuf->height = desc.height;
        dmabuf->fourcc = layout->fourcc;
        dmabuf->modifier = DRM_FORMAT_MOD_LINEAR;
        dmabuf->n_planes = layout->n_planes;
        memcpy(dmabuf->planes, layout->planes, sizeof(dmabuf->planes));
    }

    pthread_mutex_unlock(&layouts_lock);
    return status;
}
