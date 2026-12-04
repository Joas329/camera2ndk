/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>
#include <string.h>

_Static_assert((int)CAMERA2_TYPE_RATIONAL == (int)ACAMERA_TYPE_RATIONAL, "type");
_Static_assert(sizeof(camera2_rational_t) == sizeof(ACameraMetadata_rational), "rational");

/************/
/* Metadata */
/************/
void
entry_from_ndk(camera2_metadata_entry_t *entry,
               const ACameraMetadata_const_entry *e)
{
    entry->tag = e->tag;
    entry->type = (camera2_type_t)e->type;
    entry->count = e->count;
    entry->data.u8 = e->data.u8;
}

EXPORT camera_status_t camera2_metadata_get_entry(const camera2_metadata_t *metadata, uint32_t tag, camera2_metadata_entry_t *entry)
{
    if (!metadata || !entry)
        return ACAMERA_ERROR_INVALID_PARAMETER;

    ACameraMetadata_const_entry e;
    camera_status_t status = ACameraMetadata_getConstEntry(metadata->ndk, tag, &e);

    if (status != ACAMERA_OK)
        return status;

    entry_from_ndk(entry, &e);
    return ACAMERA_OK;
}

EXPORT void camera2_metadata_destroy(camera2_metadata_t *metadata)
{
    if (!metadata)
        return;
    ACameraMetadata_free(metadata->ndk);
    free(metadata);
}

/***********/
/* Manager */
/***********/
EXPORT camera2_manager_t *camera2_manager_new(void)
{
    ACameraManager *ndk = ACameraManager_create();
    if (!ndk)
        return NULL;

    camera2_manager_t *manager = calloc(1, sizeof(*manager));
    if (!manager)
    {
        ACameraManager_delete(ndk);
        return NULL;
    }
    manager->ndk = ndk;
    return manager;
}

EXPORT void camera2_manager_destroy(camera2_manager_t *manager)
{
    if (!manager)
        return;
    ACameraManager_delete(manager->ndk);
    free(manager);
}

EXPORT camera_status_t camera2_manager_get_camera_ids(camera2_manager_t *manager, camera2_id_list_t **ids)
{
    if (!manager || !ids)
        return ACAMERA_ERROR_INVALID_PARAMETER;

    ACameraIdList *ndk = NULL;
    camera_status_t status = ACameraManager_getCameraIdList(manager->ndk, &ndk);

    if (status != ACAMERA_OK)
        return status;

    camera2_id_list_t *list = calloc(1, sizeof(*list));
    if (list)
        list->ids = calloc(ndk->numCameras > 0 ? ndk->numCameras : 1, sizeof(char *));

    if (!list || !list->ids)
    {
        free(list);
        ACameraManager_deleteCameraIdList(ndk);
        return ACAMERA_ERROR_NOT_ENOUGH_MEMORY;
    }

    for (int i = 0; i < ndk->numCameras; i++)
        list->ids[i] = strdup(ndk->cameraIds[i]);
    list->count = ndk->numCameras;

    ACameraManager_deleteCameraIdList(ndk);
    *ids = list;
    return ACAMERA_OK;
}

EXPORT void camera2_id_list_destroy(camera2_id_list_t *ids)
{
    if (!ids)
        return;

    for (int i = 0; i < ids->count; i++)
        free(ids->ids[i]);

    free(ids->ids);
    free(ids);
}

EXPORT camera_status_t camera2_manager_get_characteristics(camera2_manager_t *manager, const char *camera_id, camera2_metadata_t **characteristics)
{
    if (!manager || !camera_id || !characteristics)
        return ACAMERA_ERROR_INVALID_PARAMETER;

    ACameraMetadata *ndk = NULL;
    camera_status_t status = ACameraManager_getCameraCharacteristics(manager->ndk, camera_id, &ndk);

    if (status != ACAMERA_OK)
        return status;

    camera2_metadata_t *metadata = calloc(1, sizeof(*metadata));

    if (!metadata)
    {
        ACameraMetadata_free(ndk);
        return ACAMERA_ERROR_NOT_ENOUGH_MEMORY;
    }

    metadata->ndk = ndk;
    *characteristics = metadata;
    return ACAMERA_OK;
}