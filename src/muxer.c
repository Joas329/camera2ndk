/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

EXPORT camera2_status_t
camera2_muxer_new(int fd,
                  camera2_muxer_output_format_t format,
                  camera2_muxer_t **muxer)
{
    if (fd < 0 || !muxer)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    AMediaMuxer *ndk = AMediaMuxer_new(fd, (OutputFormat)format);
    if (!ndk)
        return CAMERA2_ERROR_UNKNOWN;

    camera2_muxer_t *m = calloc(1, sizeof(*m));
    if (!m) {
        AMediaMuxer_delete(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    m->ndk = ndk;
    *muxer = m;
    return CAMERA2_OK;
}

EXPORT void
camera2_muxer_destroy(camera2_muxer_t *muxer)
{
    if (!muxer)
        return;

    AMediaMuxer_delete(muxer->ndk);
    free(muxer);
}

EXPORT camera2_status_t
camera2_muxer_set_orientation_hint(camera2_muxer_t *muxer,
                                   int degrees)
{
    if (!muxer)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaMuxer_setOrientationHint(muxer->ndk, degrees));
}

EXPORT camera2_status_t
camera2_muxer_add_track(camera2_muxer_t *muxer,
                        const camera2_media_format_t *format,
                        size_t *track)
{
    if (!muxer || !format || !track)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ssize_t index = AMediaMuxer_addTrack(muxer->ndk, format->ndk);
    if (index < 0)
        return status_from_media((media_status_t)index);

    *track = (size_t)index;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_muxer_start(camera2_muxer_t *muxer)
{
    if (!muxer)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaMuxer_start(muxer->ndk));
}

EXPORT camera2_status_t
camera2_muxer_stop(camera2_muxer_t *muxer)
{
    if (!muxer)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaMuxer_stop(muxer->ndk));
}

EXPORT camera2_status_t
camera2_muxer_write_sample_data(camera2_muxer_t *muxer,
                                size_t track,
                                const uint8_t *data,
                                const camera2_codec_buffer_info_t *info)
{
    if (!muxer || !data || !info)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    AMediaCodecBufferInfo ndk = {
        .offset = info->offset,
        .size = info->size,
        .presentationTimeUs = info->presentation_time_us,
        .flags = info->flags,
    };
    return status_from_media(AMediaMuxer_writeSampleData(muxer->ndk, track, data, &ndk));
}
