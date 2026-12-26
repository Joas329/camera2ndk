/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#define G_LOG_DOMAIN "probe"

#include <camera2/camera2.h>

#include <glib.h>

int main(void)
{
    camera2_manager_t *manager = camera2_manager_new();
    if (!manager) {
        g_warning("camera2_manager_new failed");
        return 1;
    }

    camera2_id_list_t *ids = NULL;
    camera2_status_t status = camera2_manager_get_camera_ids(manager, &ids);
    if (status != CAMERA2_OK) {
        g_warning("camera2_manager_get_camera_ids failed: %d", status);
        return 1;
    }

    g_message("%d camera(s)", ids->count);
    for (int i = 0; i < ids->count; i++) {
        camera2_metadata_t *characteristics = NULL;
        if (camera2_manager_get_characteristics(manager, ids->ids[i], &characteristics) != CAMERA2_OK)
            continue;

        camera2_metadata_entry_t facing = { 0 }, level = { 0 };
        camera2_metadata_get_entry(characteristics, CAMERA2_LENS_FACING, &facing);
        camera2_metadata_get_entry(characteristics, CAMERA2_INFO_SUPPORTED_HARDWARE_LEVEL, &level);

        /* raw values: facing 0=front 1=back 2=external
         * level  0=LIMITED 1=FULL 2=LEGACY 3=LEVEL_3 4=EXTERNAL */
        g_message("camera %s: facing=%d hardware_level=%d", ids->ids[i],
                  facing.count ? facing.data.u8[0] : -1,
                  level.count ? level.data.u8[0] : -1);

        camera2_video_profile_list_t *profiles = NULL;
        if (camera2_video_profiles_get(ids->ids[i], &profiles) == CAMERA2_OK) {
            for (size_t j = 0; j < profiles->count; j++) {
                const camera2_video_profile_t *p = &profiles->profiles[j];
                g_message("  video %dx%d %s, %d bit/s, %d fps", p->width, p->height,
                          p->mime, p->bit_rate, p->frame_rate);
            }
            camera2_video_profile_list_destroy(profiles);
        }
        camera2_metadata_destroy(characteristics);
    }

    camera2_id_list_destroy(ids);
    camera2_manager_destroy(manager);
    return 0;
}
