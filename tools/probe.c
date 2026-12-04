/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include <camera2/camera2.h>

#include <stdio.h>

int main(void)
{
    camera2_manager_t *manager = camera2_manager_new();
    if (!manager) {
        fprintf(stderr, "camera2_manager_new failed (run with CAMERA2NDK_HYBRIS_DEBUG=1)\n");
        return 1;
    }

    camera2_id_list_t *ids = NULL;
    camera_status_t status = camera2_manager_get_camera_ids(manager, &ids);
    if (status != ACAMERA_OK) {
        fprintf(stderr, "camera2_manager_get_camera_ids failed: %d\n", status);
        return 1;
    }

    printf("%d camera(s)\n", ids->count);
    for (int i = 0; i < ids->count; i++) {
        camera2_metadata_t *characteristics = NULL;
        if (camera2_manager_get_characteristics(manager, ids->ids[i], &characteristics) != ACAMERA_OK)
            continue;

        camera2_metadata_entry_t facing = { 0 }, level = { 0 };
        camera2_metadata_get_entry(characteristics, ACAMERA_LENS_FACING, &facing);
        camera2_metadata_get_entry(characteristics, ACAMERA_INFO_SUPPORTED_HARDWARE_LEVEL, &level);

        /* raw values: facing 0=front 1=back 2=external
         * level  0=LIMITED 1=FULL 2=LEGACY 3=LEVEL_3 4=EXTERNAL */
        printf("camera %s: facing=%d hardware_level=%d\n", ids->ids[i],
               facing.count ? facing.data.u8[0] : -1,
               level.count ? level.data.u8[0] : -1);
        camera2_metadata_destroy(characteristics);
    }

    camera2_id_list_destroy(ids);
    camera2_manager_destroy(manager);
    return 0;
}
