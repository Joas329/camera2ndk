/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

/* Names of the device's key variables, indexed by camera2_format_key_t. */
static const char *const key_symbols[] = {
    [CAMERA2_FORMAT_KEY_MIME] = "AMEDIAFORMAT_KEY_MIME",
    [CAMERA2_FORMAT_KEY_WIDTH] = "AMEDIAFORMAT_KEY_WIDTH",
    [CAMERA2_FORMAT_KEY_HEIGHT] = "AMEDIAFORMAT_KEY_HEIGHT",
    [CAMERA2_FORMAT_KEY_BIT_RATE] = "AMEDIAFORMAT_KEY_BIT_RATE",
    [CAMERA2_FORMAT_KEY_FRAME_RATE] = "AMEDIAFORMAT_KEY_FRAME_RATE",
    [CAMERA2_FORMAT_KEY_I_FRAME_INTERVAL] = "AMEDIAFORMAT_KEY_I_FRAME_INTERVAL",
    [CAMERA2_FORMAT_KEY_COLOR_FORMAT] = "AMEDIAFORMAT_KEY_COLOR_FORMAT",
    [CAMERA2_FORMAT_KEY_SAMPLE_RATE] = "AMEDIAFORMAT_KEY_SAMPLE_RATE",
    [CAMERA2_FORMAT_KEY_CHANNEL_COUNT] = "AMEDIAFORMAT_KEY_CHANNEL_COUNT",
    [CAMERA2_FORMAT_KEY_AAC_PROFILE] = "AMEDIAFORMAT_KEY_AAC_PROFILE",
    [CAMERA2_FORMAT_KEY_MAX_INPUT_SIZE] = "AMEDIAFORMAT_KEY_MAX_INPUT_SIZE",
};

static const char *
format_key(camera2_format_key_t key)
{
    if ((size_t)key >= sizeof(key_symbols) / sizeof(key_symbols[0]))
        return NULL;

    const char *const *variable = ndk_symbol(NDK_MEDIA, key_symbols[key]);
    return variable ? *variable : NULL;
}

camera2_status_t
media_format_wrap(AMediaFormat *ndk,
            camera2_media_format_t **format)
{
    camera2_media_format_t *f = calloc(1, sizeof(*f));
    if (!f) {
        AMediaFormat_delete(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    f->ndk = ndk;
    *format = f;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_media_format_new(camera2_media_format_t **format)
{
    if (!format)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    AMediaFormat *ndk = AMediaFormat_new();
    if (!ndk)
        return CAMERA2_ERROR_UNSUPPORTED;

    return media_format_wrap(ndk, format);
}

EXPORT void
camera2_media_format_destroy(camera2_media_format_t *format)
{
    if (!format)
        return;

    AMediaFormat_delete(format->ndk);
    free(format);
}

EXPORT void
camera2_media_format_set_int32(camera2_media_format_t *format,
                               camera2_format_key_t key,
                               int32_t value)
{
    const char *name = format_key(key);

    if (format && name)
        AMediaFormat_setInt32(format->ndk, name, value);
}

EXPORT void
camera2_media_format_set_string(camera2_media_format_t *format,
                                camera2_format_key_t key,
                                const char *value)
{
    const char *name = format_key(key);

    if (format && name && value)
        AMediaFormat_setString(format->ndk, name, value);
}

EXPORT bool
camera2_media_format_get_int32(const camera2_media_format_t *format,
                               camera2_format_key_t key,
                               int32_t *value)
{
    const char *name = format_key(key);

    if (!format || !name || !value)
        return false;

    return AMediaFormat_getInt32(format->ndk, name, value);
}

EXPORT const char *
camera2_media_format_to_string(const camera2_media_format_t *format)
{
    if (!format)
        return NULL;

    return AMediaFormat_toString(format->ndk);
}
