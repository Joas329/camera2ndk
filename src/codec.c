/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

EXPORT camera2_status_t
camera2_codec_new_encoder(const char *mime,
                          camera2_codec_t **codec)
{
    if (!mime || !codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    AMediaCodec *ndk = AMediaCodec_createEncoderByType(mime);
    if (!ndk)
        return CAMERA2_ERROR_UNSUPPORTED;

    camera2_codec_t *c = calloc(1, sizeof(*c));
    if (!c) {
        AMediaCodec_delete(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    c->ndk = ndk;
    *codec = c;
    return CAMERA2_OK;
}

EXPORT void
camera2_codec_destroy(camera2_codec_t *codec)
{
    if (!codec)
        return;

    AMediaCodec_delete(codec->ndk);
    free(codec);
}

EXPORT camera2_status_t
camera2_codec_configure(camera2_codec_t *codec,
                        const camera2_media_format_t *format,
                        camera2_window_t *surface,
                        uint32_t flags)
{
    if (!codec || !format)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_configure(codec->ndk, format->ndk, (ANativeWindow *)surface, NULL, flags));
}

EXPORT camera2_status_t
camera2_codec_create_input_surface(camera2_codec_t *codec,
                                   camera2_window_t **surface)
{
    if (!codec || !surface)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ANativeWindow *ndk = NULL;
    media_status_t status = AMediaCodec_createInputSurface(codec->ndk, &ndk);
    if (status != AMEDIA_OK)
        return status_from_media(status);

    *surface = (camera2_window_t *)ndk;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_codec_create_persistent_input_surface(camera2_window_t **surface)
{
    if (!surface)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ANativeWindow *ndk = NULL;
    media_status_t status = AMediaCodec_createPersistentInputSurface(&ndk);
    if (status != AMEDIA_OK)
        return status_from_media(status);

    *surface = (camera2_window_t *)ndk;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_codec_set_input_surface(camera2_codec_t *codec,
                                camera2_window_t *surface)
{
    if (!codec || !surface)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_setInputSurface(codec->ndk, (ANativeWindow *)surface));
}

EXPORT camera2_status_t
camera2_codec_start(camera2_codec_t *codec)
{
    if (!codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_start(codec->ndk));
}

EXPORT camera2_status_t
camera2_codec_stop(camera2_codec_t *codec)
{
    if (!codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_stop(codec->ndk));
}

EXPORT camera2_status_t
camera2_codec_signal_end_of_input_stream(camera2_codec_t *codec)
{
    if (!codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_signalEndOfInputStream(codec->ndk));
}

EXPORT ssize_t
camera2_codec_dequeue_input_buffer(camera2_codec_t *codec,
                                   int64_t timeout_us)
{
    if (!codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return AMediaCodec_dequeueInputBuffer(codec->ndk, timeout_us);
}

EXPORT uint8_t *
camera2_codec_get_input_buffer(camera2_codec_t *codec,
                               size_t index,
                               size_t *size)
{
    size_t ignored;

    if (!codec)
        return NULL;

    if (!size)
        size = &ignored;
    return AMediaCodec_getInputBuffer(codec->ndk, index, size);
}

EXPORT camera2_status_t
camera2_codec_queue_input_buffer(camera2_codec_t *codec,
                                 size_t index,
                                 size_t offset,
                                 size_t size,
                                 int64_t presentation_time_us,
                                 uint32_t flags)
{
    if (!codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_queueInputBuffer(codec->ndk, index, (off_t)offset, size, (uint64_t)presentation_time_us, flags));
}

EXPORT ssize_t
camera2_codec_dequeue_output_buffer(camera2_codec_t *codec,
                                    camera2_codec_buffer_info_t *info,
                                    int64_t timeout_us)
{
    if (!codec || !info)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    AMediaCodecBufferInfo ndk = { 0 };
    ssize_t index = AMediaCodec_dequeueOutputBuffer(codec->ndk, &ndk, timeout_us);

    info->offset = ndk.offset;
    info->size = ndk.size;
    info->presentation_time_us = ndk.presentationTimeUs;
    info->flags = ndk.flags;
    return index;
}

EXPORT uint8_t *
camera2_codec_get_output_buffer(camera2_codec_t *codec,
                                size_t index,
                                size_t *size)
{
    size_t ignored;

    if (!codec)
        return NULL;

    return AMediaCodec_getOutputBuffer(codec->ndk, index, size ? size : &ignored);
}

EXPORT camera2_status_t
camera2_codec_release_output_buffer(camera2_codec_t *codec,
                                    size_t index)
{
    if (!codec)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_media(AMediaCodec_releaseOutputBuffer(codec->ndk, index, false));
}

EXPORT camera2_status_t
camera2_codec_get_output_format(camera2_codec_t *codec,
                                camera2_media_format_t **format)
{
    if (!codec || !format)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    AMediaFormat *ndk = AMediaCodec_getOutputFormat(codec->ndk);
    if (!ndk)
        return CAMERA2_ERROR_UNKNOWN;

    return media_format_wrap(ndk, format);
}

EXPORT void
camera2_window_release(camera2_window_t *window)
{
    if (window)
        ANativeWindow_release((ANativeWindow *)window);
}
