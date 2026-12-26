/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <glib.h>
#include <string.h>

/* Where Android's MediaProfiles looks for the file, first one found wins. */
static const char *const paths[] = {
    "/odm/etc/media_profiles_V1_0.xml",
    "/vendor/etc/media_profiles_V1_0.xml",
    "/vendor/etc/media_profiles.xml",
    "/system/etc/media_profiles.xml",
};

static const struct {
    const char *name;
    const char *mime;
} codecs[] = {
    { "h263", "video/3gpp" },
    { "h264", CAMERA2_MIME_VIDEO_AVC },
    { "m4v", "video/mp4v-es" },
    { "hevc", CAMERA2_MIME_VIDEO_HEVC },
    { "vp8", "video/x-vnd.on2.vp8" },
    { "vp9", "video/x-vnd.on2.vp9" },
};

struct parser {
    const char *camera_id;
    bool camera;
    bool profile;
    GArray *profiles;
};

static const char *
codec_mime(const char *name)
{
    for (size_t i = 0; i < G_N_ELEMENTS(codecs); i++) {
        if (!strcmp(codecs[i].name, name))
            return codecs[i].mime;
    }
    return NULL;
}

static bool
is_size_quality(const char *quality)
{
    if (!strcmp(quality, "low") || !strcmp(quality, "high"))
        return false;
    if (g_str_has_prefix(quality, "timelapse"))
        return false;
    if (g_str_has_prefix(quality, "highspeed"))
        return false;
    return true;
}

static const char *
attribute(const char **names,
          const char **values,
          const char *name)
{
    for (size_t i = 0; names[i]; i++) {
        if (!strcmp(names[i], name))
            return values[i];
    }
    return NULL;
}

static int32_t
attribute_int(const char **names,
              const char **values,
              const char *name)
{
    const char *value = attribute(names, values, name);

    if (!value)
        return 0;
    return (int32_t)g_ascii_strtoll(value, NULL, 10);
}

static void
add_video(struct parser *parser,
          const char **names,
          const char **values)
{
    const char *codec = attribute(names, values, "codec");
    camera2_video_profile_t profile = { 0 };

    if (!codec)
        return;
    profile.mime = codec_mime(codec);
    if (!profile.mime)
        return;

    profile.width = attribute_int(names, values, "width");
    profile.height = attribute_int(names, values, "height");
    profile.bit_rate = attribute_int(names, values, "bitRate");
    profile.frame_rate = attribute_int(names, values, "frameRate");
    if (profile.width <= 0 || profile.height <= 0 || profile.bit_rate <= 0)
        return;

    g_array_append_val(parser->profiles, profile);
}

static void
start_element(GMarkupParseContext *context,
              const char *element,
              const char **names,
              const char **values,
              gpointer data,
              GError **error)
{
    struct parser *parser = data;
    const char *value;

    (void)context;
    (void)error;

    if (!strcmp(element, "CamcorderProfiles")) {
        value = attribute(names, values, "cameraId");
        parser->camera = value && !strcmp(value, parser->camera_id);
    } else if (!strcmp(element, "EncoderProfile")) {
        value = attribute(names, values, "quality");
        parser->profile = parser->camera && value && is_size_quality(value);
    } else if (!strcmp(element, "Video") && parser->profile) {
        add_video(parser, names, values);
    }
}

static void
end_element(GMarkupParseContext *context,
            const char *element,
            gpointer data,
            GError **error)
{
    struct parser *parser = data;

    (void)context;
    (void)error;

    if (!strcmp(element, "CamcorderProfiles"))
        parser->camera = false;
    else if (!strcmp(element, "EncoderProfile"))
        parser->profile = false;
}

static const GMarkupParser callbacks = {
    .start_element = start_element,
    .end_element = end_element,
};

static bool
parse(const char *path,
      struct parser *parser)
{
    GMarkupParseContext *context;
    char *text = NULL;
    gsize length = 0;
    bool ok;

    if (!g_file_get_contents(path, &text, &length, NULL))
        return false;

    context = g_markup_parse_context_new(&callbacks, 0, parser, NULL);
    ok = g_markup_parse_context_parse(context, text, length, NULL) &&
         g_markup_parse_context_end_parse(context, NULL);
    g_markup_parse_context_free(context);
    g_free(text);
    return ok;
}

EXPORT camera2_status_t
camera2_video_profiles_get(const char *camera_id,
                           camera2_video_profile_list_t **list)
{
    struct parser parser = { 0 };
    const char *path = NULL;
    camera2_video_profile_list_t *l;

    if (!camera_id || !list)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    for (size_t i = 0; i < G_N_ELEMENTS(paths); i++) {
        if (g_file_test(paths[i], G_FILE_TEST_IS_REGULAR)) {
            path = paths[i];
            break;
        }
    }
    if (!path)
        return CAMERA2_ERROR_UNSUPPORTED;

    parser.camera_id = camera_id;
    parser.profiles = g_array_new(FALSE, FALSE, sizeof(camera2_video_profile_t));
    if (!parse(path, &parser)) {
        g_array_free(parser.profiles, TRUE);
        return CAMERA2_ERROR_UNSUPPORTED;
    }

    l = g_new0(camera2_video_profile_list_t, 1);
    l->count = parser.profiles->len;
    l->profiles = (camera2_video_profile_t *)g_array_free(parser.profiles, FALSE);
    *list = l;
    return CAMERA2_OK;
}

EXPORT void
camera2_video_profile_list_destroy(camera2_video_profile_list_t *list)
{
    if (!list)
        return;

    g_free(list->profiles);
    g_free(list);
}
