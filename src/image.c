/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGBA_8888 == (int)AIMAGE_FORMAT_RGBA_8888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGBX_8888 == (int)AIMAGE_FORMAT_RGBX_8888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGB_888 == (int)AIMAGE_FORMAT_RGB_888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGB_565 == (int)AIMAGE_FORMAT_RGB_565, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RGBA_FP16 == (int)AIMAGE_FORMAT_RGBA_FP16, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW16 == (int)AIMAGE_FORMAT_RAW16, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_PRIVATE == (int)AIMAGE_FORMAT_PRIVATE, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_YUV_420_888 == (int)AIMAGE_FORMAT_YUV_420_888, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW_PRIVATE == (int)AIMAGE_FORMAT_RAW_PRIVATE, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW10 == (int)AIMAGE_FORMAT_RAW10, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_RAW12 == (int)AIMAGE_FORMAT_RAW12, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_JPEG == (int)AIMAGE_FORMAT_JPEG, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_DEPTH_POINT_CLOUD == (int)AIMAGE_FORMAT_DEPTH_POINT_CLOUD, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_Y8 == (int)AIMAGE_FORMAT_Y8, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_DEPTH16 == (int)AIMAGE_FORMAT_DEPTH16, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_HEIC == (int)AIMAGE_FORMAT_HEIC, "image format");
_Static_assert((int)CAMERA2_IMAGE_FORMAT_DEPTH_JPEG == (int)AIMAGE_FORMAT_DEPTH_JPEG, "image format");
_Static_assert(sizeof(camera2_rect_t) == sizeof(AImageCropRect), "rect");

/****************/
/* Image reader */
/****************/

/*
 * Trampolines: Android calls these with the camera2_image_reader_t as
 * context, and they call the application's listener with it.
 */
static void
on_image_available(void *context,
                   AImageReader *ndk)
{
    (void)ndk;
    camera2_image_reader_t *reader = context;

    if (reader->image_listener.on_image_available)
        reader->image_listener.on_image_available(reader, reader->image_listener.user_data);
}

static void
on_buffer_removed(void *context,
                  AImageReader *ndk,
                  AHardwareBuffer *buffer)
{
    (void)ndk;
    camera2_image_reader_t *reader = context;

    if (reader->buffer_removed_listener.on_buffer_removed)
        reader->buffer_removed_listener.on_buffer_removed(reader, (camera2_hardware_buffer_t *)buffer,
                                                          reader->buffer_removed_listener.user_data);
}

/* Wrap a new Android reader. On failure the Android reader is freed. */
static media_status_t
wrap_reader(AImageReader *ndk,
            camera2_image_reader_t **reader)
{
    camera2_image_reader_t *r = calloc(1, sizeof(*r));
    if (!r) {
        AImageReader_delete(ndk);
        return AMEDIA_ERROR_UNKNOWN;
    }

    r->ndk = ndk;
    *reader = r;
    return AMEDIA_OK;
}

EXPORT media_status_t
camera2_image_reader_new(int32_t width,
                         int32_t height,
                         int32_t format,
                         int32_t max_images,
                         camera2_image_reader_t **reader)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImageReader *ndk = NULL;
    media_status_t status = AImageReader_new(width, height, format, max_images, &ndk);
    if (status != AMEDIA_OK)
        return status;

    return wrap_reader(ndk, reader);
}

EXPORT media_status_t
camera2_image_reader_new_with_usage(int32_t width,
                                    int32_t height,
                                    int32_t format,
                                    uint64_t usage,
                                    int32_t max_images,
                                    camera2_image_reader_t **reader)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImageReader *ndk = NULL;
    media_status_t status = AImageReader_newWithUsage(width, height, format, usage, max_images, &ndk);
    if (status != AMEDIA_OK)
        return status;

    return wrap_reader(ndk, reader);
}

EXPORT media_status_t
camera2_image_reader_new_with_data_space(int32_t width,
                                         int32_t height,
                                         uint64_t usage,
                                         int32_t max_images,
                                         uint32_t hardware_buffer_format,
                                         int32_t data_space,
                                         camera2_image_reader_t **reader)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImageReader *ndk = NULL;
    media_status_t status = AImageReader_newWithDataSpace(width, height, usage, max_images,
                                                          hardware_buffer_format, data_space, &ndk);
    if (status != AMEDIA_OK)
        return status;

    return wrap_reader(ndk, reader);
}

EXPORT void
camera2_image_reader_destroy(camera2_image_reader_t *reader)
{
    if (!reader)
        return;

    AImageReader_delete(reader->ndk);
    free(reader);
}

EXPORT media_status_t
camera2_image_reader_get_window(camera2_image_reader_t *reader,
                                camera2_window_t **window)
{
    if (!reader || !window)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    ANativeWindow *ndk = NULL;
    media_status_t status = AImageReader_getWindow(reader->ndk, &ndk);
    if (status != AMEDIA_OK)
        return status;

    *window = (camera2_window_t *)ndk;
    return AMEDIA_OK;
}

EXPORT media_status_t
camera2_image_reader_get_width(const camera2_image_reader_t *reader,
                               int32_t *width)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImageReader_getWidth(reader->ndk, width);
}

EXPORT media_status_t
camera2_image_reader_get_height(const camera2_image_reader_t *reader,
                                int32_t *height)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImageReader_getHeight(reader->ndk, height);
}

EXPORT media_status_t
camera2_image_reader_get_format(const camera2_image_reader_t *reader,
                                int32_t *format)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImageReader_getFormat(reader->ndk, format);
}

EXPORT media_status_t
camera2_image_reader_get_max_images(const camera2_image_reader_t *reader,
                                    int32_t *max_images)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImageReader_getMaxImages(reader->ndk, max_images);
}

/* Wrap a newly acquired Android image. On failure the image goes back to
 * the reader. */
static media_status_t
wrap_image(AImage *ndk,
           camera2_image_t **image)
{
    camera2_image_t *i = malloc(sizeof(*i));
    if (!i) {
        AImage_delete(ndk);
        return AMEDIA_ERROR_UNKNOWN;
    }

    i->ndk = ndk;
    *image = i;
    return AMEDIA_OK;
}

EXPORT media_status_t
camera2_image_reader_acquire_next_image(camera2_image_reader_t *reader,
                                        camera2_image_t **image)
{
    if (!reader || !image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImage *ndk = NULL;
    media_status_t status = AImageReader_acquireNextImage(reader->ndk, &ndk);
    if (status != AMEDIA_OK)
        return status;

    return wrap_image(ndk, image);
}

EXPORT media_status_t
camera2_image_reader_acquire_latest_image(camera2_image_reader_t *reader,
                                          camera2_image_t **image)
{
    if (!reader || !image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImage *ndk = NULL;
    media_status_t status = AImageReader_acquireLatestImage(reader->ndk, &ndk);
    if (status != AMEDIA_OK)
        return status;

    return wrap_image(ndk, image);
}

EXPORT media_status_t
camera2_image_reader_acquire_next_image_async(camera2_image_reader_t *reader,
                                              camera2_image_t **image,
                                              int *acquire_fence_fd)
{
    if (!reader || !image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImage *ndk = NULL;
    media_status_t status = AImageReader_acquireNextImageAsync(reader->ndk, &ndk, acquire_fence_fd);
    if (status != AMEDIA_OK)
        return status;

    return wrap_image(ndk, image);
}

EXPORT media_status_t
camera2_image_reader_acquire_latest_image_async(camera2_image_reader_t *reader,
                                                camera2_image_t **image,
                                                int *acquire_fence_fd)
{
    if (!reader || !image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImage *ndk = NULL;
    media_status_t status = AImageReader_acquireLatestImageAsync(reader->ndk, &ndk, acquire_fence_fd);
    if (status != AMEDIA_OK)
        return status;

    return wrap_image(ndk, image);
}

EXPORT media_status_t
camera2_image_reader_set_image_listener(camera2_image_reader_t *reader,
                                        const camera2_image_listener_t *listener)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    if (!listener)
        return AImageReader_setImageListener(reader->ndk, NULL);

    reader->image_listener = *listener;

    /* Android copies the struct, so it can live on the stack. */
    AImageReader_ImageListener ndk = {
        .context = reader,
        .onImageAvailable = on_image_available,
    };
    return AImageReader_setImageListener(reader->ndk, &ndk);
}

EXPORT media_status_t
camera2_image_reader_set_buffer_removed_listener(camera2_image_reader_t *reader,
                                                 const camera2_buffer_removed_listener_t *listener)
{
    if (!reader)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    if (!listener)
        return AImageReader_setBufferRemovedListener(reader->ndk, NULL);

    reader->buffer_removed_listener = *listener;

    AImageReader_BufferRemovedListener ndk = {
        .context = reader,
        .onBufferRemoved = on_buffer_removed,
    };
    return AImageReader_setBufferRemovedListener(reader->ndk, &ndk);
}

/*********/
/* Image */
/*********/

EXPORT void
camera2_image_destroy(camera2_image_t *image)
{
    if (!image)
        return;

    AImage_delete(image->ndk);
    free(image);
}

EXPORT void
camera2_image_destroy_async(camera2_image_t *image,
                            int release_fence_fd)
{
    if (!image)
        return;

    AImage_deleteAsync(image->ndk, release_fence_fd);
    free(image);
}

EXPORT media_status_t
camera2_image_get_width(const camera2_image_t *image,
                        int32_t *width)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getWidth(image->ndk, width);
}

EXPORT media_status_t
camera2_image_get_height(const camera2_image_t *image,
                         int32_t *height)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getHeight(image->ndk, height);
}

EXPORT media_status_t
camera2_image_get_format(const camera2_image_t *image,
                         int32_t *format)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getFormat(image->ndk, format);
}

EXPORT media_status_t
camera2_image_get_timestamp(const camera2_image_t *image,
                            int64_t *timestamp_ns)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getTimestamp(image->ndk, timestamp_ns);
}

EXPORT media_status_t
camera2_image_get_number_of_planes(const camera2_image_t *image,
                                   int32_t *count)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getNumberOfPlanes(image->ndk, count);
}

EXPORT media_status_t
camera2_image_get_data_space(const camera2_image_t *image,
                             int32_t *data_space)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getDataSpace(image->ndk, data_space);
}

EXPORT media_status_t
camera2_image_get_crop_rect(const camera2_image_t *image,
                            camera2_rect_t *rect)
{
    if (!image || !rect)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AImageCropRect ndk;
    media_status_t status = AImage_getCropRect(image->ndk, &ndk);
    if (status != AMEDIA_OK)
        return status;

    rect->left = ndk.left;
    rect->top = ndk.top;
    rect->right = ndk.right;
    rect->bottom = ndk.bottom;
    return AMEDIA_OK;
}

EXPORT media_status_t
camera2_image_get_plane_pixel_stride(const camera2_image_t *image,
                                     int plane,
                                     int32_t *pixel_stride)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getPlanePixelStride(image->ndk, plane, pixel_stride);
}

EXPORT media_status_t
camera2_image_get_plane_row_stride(const camera2_image_t *image,
                                   int plane,
                                   int32_t *row_stride)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getPlaneRowStride(image->ndk, plane, row_stride);
}

EXPORT media_status_t
camera2_image_get_plane_data(const camera2_image_t *image,
                             int plane,
                             uint8_t **data,
                             int *length)
{
    if (!image)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    return AImage_getPlaneData(image->ndk, plane, data, length);
}

EXPORT media_status_t
camera2_image_get_hardware_buffer(const camera2_image_t *image,
                                  camera2_hardware_buffer_t **buffer)
{
    if (!image || !buffer)
        return AMEDIA_ERROR_INVALID_PARAMETER;

    AHardwareBuffer *ndk = NULL;
    media_status_t status = AImage_getHardwareBuffer(image->ndk, &ndk);
    if (status != AMEDIA_OK)
        return status;

    *buffer = (camera2_hardware_buffer_t *)ndk;
    return AMEDIA_OK;
}
