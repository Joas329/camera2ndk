/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>

_Static_assert((int)CAMERA2_TYPE_RATIONAL == (int)ACAMERA_TYPE_RATIONAL, "type");
_Static_assert(sizeof(camera2_rational_t) == sizeof(ACameraMetadata_rational), "rational");

/* Metadata */

void
entry_from_ndk(camera2_metadata_entry_t *entry,
               const ACameraMetadata_const_entry *e)
{
    entry->tag = e->tag;
    entry->type = (camera2_type_t)e->type;
    entry->count = e->count;
    entry->data.u8 = e->data.u8;
}

EXPORT camera2_status_t
camera2_metadata_get_entry(const camera2_metadata_t *metadata,
                           uint32_t tag,
                           camera2_metadata_entry_t *entry)
{
    if (!metadata || !entry)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACameraMetadata_const_entry e;
    camera_status_t status = ACameraMetadata_getConstEntry(metadata->ndk, tag, &e);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    entry_from_ndk(entry, &e);
    return CAMERA2_OK;
}

EXPORT void
camera2_metadata_destroy(camera2_metadata_t *metadata)
{
    if (!metadata)
        return;
    ACameraMetadata_free(metadata->ndk);
    free(metadata);
}

EXPORT camera2_status_t
camera2_metadata_get_all_tags(const camera2_metadata_t *metadata,
                              int32_t *count,
                              const uint32_t **tags)
{
    if (!metadata)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACameraMetadata_getAllTags(metadata->ndk, count, tags));
}

EXPORT camera2_metadata_t *
camera2_metadata_copy(const camera2_metadata_t *metadata)
{
    if (!metadata)
        return NULL;

    camera2_metadata_t *copy = calloc(1, sizeof(*copy));
    if (!copy)
        return NULL;

    copy->ndk = ACameraMetadata_copy(metadata->ndk);
    if (!copy->ndk) {
        free(copy);
        return NULL;
    }

    return copy;
}

EXPORT bool
camera2_metadata_is_logical_multi_camera(const camera2_metadata_t *characteristics,
                                         size_t *count,
                                         const char *const **physical_ids)
{
    if (!characteristics)
        return false;

    return ACameraMetadata_isLogicalMultiCamera(characteristics->ndk, count, physical_ids);
}

/* Manager */

struct availability {
    struct availability *next;
    atomic_bool active;
    bool extended;
    camera2_extended_availability_listener_t listener;
    union {
        ACameraManager_AvailabilityCallbacks basic;
        ACameraManager_ExtendedAvailabilityCallbacks extended;
    } ndk;
};

static void
on_camera_available(void *context,
                    const char *camera_id)
{
    struct availability *a = context;

    if (atomic_load(&a->active) && a->listener.on_camera_available)
        a->listener.on_camera_available(camera_id, a->listener.user_data);
}

static void
on_camera_unavailable(void *context,
                      const char *camera_id)
{
    struct availability *a = context;

    if (atomic_load(&a->active) && a->listener.on_camera_unavailable)
        a->listener.on_camera_unavailable(camera_id, a->listener.user_data);
}

static void
on_camera_access_priorities_changed(void *context)
{
    struct availability *a = context;

    if (atomic_load(&a->active) && a->listener.on_camera_access_priorities_changed)
        a->listener.on_camera_access_priorities_changed(a->listener.user_data);
}

static void
on_physical_camera_available(void *context,
                             const char *camera_id,
                             const char *physical_camera_id)
{
    struct availability *a = context;

    if (atomic_load(&a->active) && a->listener.on_physical_camera_available)
        a->listener.on_physical_camera_available(camera_id, physical_camera_id,
                                                 a->listener.user_data);
}

static void
on_physical_camera_unavailable(void *context,
                               const char *camera_id,
                               const char *physical_camera_id)
{
    struct availability *a = context;

    if (atomic_load(&a->active) && a->listener.on_physical_camera_unavailable)
        a->listener.on_physical_camera_unavailable(camera_id, physical_camera_id,
                                                   a->listener.user_data);
}

static bool
same_listener(const camera2_extended_availability_listener_t *a,
              const camera2_extended_availability_listener_t *b)
{
    return a->user_data == b->user_data &&
           a->on_camera_available == b->on_camera_available &&
           a->on_camera_unavailable == b->on_camera_unavailable &&
           a->on_camera_access_priorities_changed == b->on_camera_access_priorities_changed &&
           a->on_physical_camera_available == b->on_physical_camera_available &&
           a->on_physical_camera_unavailable == b->on_physical_camera_unavailable;
}

static camera2_status_t
register_availability(camera2_manager_t *manager,
                      const camera2_extended_availability_listener_t *listener,
                      bool extended)
{
    struct availability *a = calloc(1, sizeof(*a));
    if (!a)
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;

    a->listener = *listener;
    a->extended = extended;
    atomic_init(&a->active, true);

    ACameraManager_AvailabilityCallbacks basic = {
        .context = a,
        .onCameraAvailable = on_camera_available,
        .onCameraUnavailable = on_camera_unavailable,
    };
    camera_status_t status;

    if (extended) {
        a->ndk.extended = (ACameraManager_ExtendedAvailabilityCallbacks) {
            .availabilityCallbacks = basic,
            .onCameraAccessPrioritiesChanged = on_camera_access_priorities_changed,
            .onPhysicalCameraAvailable = on_physical_camera_available,
            .onPhysicalCameraUnavailable = on_physical_camera_unavailable,
        };
        status = ACameraManager_registerExtendedAvailabilityCallback(manager->ndk, &a->ndk.extended);
    } else {
        a->ndk.basic = basic;
        status = ACameraManager_registerAvailabilityCallback(manager->ndk, &a->ndk.basic);
    }

    if (status != ACAMERA_OK) {
        free(a);
        return status_from_camera(status);
    }

    pthread_mutex_lock(&manager->lock);
    a->next = manager->availability;
    manager->availability = a;
    pthread_mutex_unlock(&manager->lock);
    return CAMERA2_OK;
}

static camera2_status_t
unregister_availability(camera2_manager_t *manager,
                        const camera2_extended_availability_listener_t *listener,
                        bool extended)
{
    camera_status_t status = ACAMERA_ERROR_INVALID_PARAMETER;

    pthread_mutex_lock(&manager->lock);
    for (struct availability *a = manager->availability; a; a = a->next) {
        if (a->extended != extended || !atomic_load(&a->active) || !same_listener(&a->listener, listener))
            continue;

        if (extended)
            status = ACameraManager_unregisterExtendedAvailabilityCallback(manager->ndk, &a->ndk.extended);
        else
            status = ACameraManager_unregisterAvailabilityCallback(manager->ndk, &a->ndk.basic);

        if (status == ACAMERA_OK)
            atomic_store(&a->active, false);
        break;
    }
    pthread_mutex_unlock(&manager->lock);
    return status_from_camera(status);
}

/* The basic listener is the extended one with the extra callbacks NULL. */
static camera2_extended_availability_listener_t
extend(const camera2_availability_listener_t *listener)
{
    return (camera2_extended_availability_listener_t) {
        .user_data = listener->user_data,
        .on_camera_available = listener->on_camera_available,
        .on_camera_unavailable = listener->on_camera_unavailable,
    };
}

EXPORT camera2_manager_t *
camera2_manager_new(void)
{
    ACameraManager *ndk = ACameraManager_create();
    if (!ndk)
        return NULL;

    camera2_manager_t *manager = calloc(1, sizeof(*manager));
    if (!manager) {
        ACameraManager_delete(ndk);
        return NULL;
    }
    manager->ndk = ndk;
    pthread_mutex_init(&manager->lock, NULL);
    return manager;
}

EXPORT void
camera2_manager_destroy(camera2_manager_t *manager)
{
    if (!manager)
        return;
    ACameraManager_delete(manager->ndk);

    struct availability *a = manager->availability;
    while (a) {
        struct availability *next = a->next;
        free(a);
        a = next;
    }
    pthread_mutex_destroy(&manager->lock);
    free(manager);
}

EXPORT camera2_status_t
camera2_manager_get_camera_ids(camera2_manager_t *manager,
                               camera2_id_list_t **ids)
{
    if (!manager || !ids)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACameraIdList *ndk = NULL;
    camera_status_t status = ACameraManager_getCameraIdList(manager->ndk, &ndk);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    camera2_id_list_t *list = calloc(1, sizeof(*list));
    if (list)
        list->ids = calloc(ndk->numCameras > 0 ? ndk->numCameras : 1, sizeof(char *));

    if (!list || !list->ids) {
        free(list);
        ACameraManager_deleteCameraIdList(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    for (int i = 0; i < ndk->numCameras; i++)
        list->ids[i] = strdup(ndk->cameraIds[i]);
    list->count = ndk->numCameras;

    ACameraManager_deleteCameraIdList(ndk);
    *ids = list;
    return CAMERA2_OK;
}

EXPORT void
camera2_id_list_destroy(camera2_id_list_t *ids)
{
    if (!ids)
        return;

    for (int i = 0; i < ids->count; i++)
        free(ids->ids[i]);

    free(ids->ids);
    free(ids);
}

EXPORT camera2_status_t
camera2_manager_get_characteristics(camera2_manager_t *manager,
                                    const char *camera_id,
                                    camera2_metadata_t **characteristics)
{
    if (!manager || !camera_id || !characteristics)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACameraMetadata *ndk = NULL;
    camera_status_t status = ACameraManager_getCameraCharacteristics(manager->ndk, camera_id, &ndk);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    camera2_metadata_t *metadata = calloc(1, sizeof(*metadata));

    if (!metadata) {
        ACameraMetadata_free(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    metadata->ndk = ndk;
    *characteristics = metadata;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_manager_register_availability_callback(camera2_manager_t *manager,
                                               const camera2_availability_listener_t *listener)
{
    if (!manager || !listener)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera2_extended_availability_listener_t extended = extend(listener);
    return register_availability(manager, &extended, false);
}

EXPORT camera2_status_t
camera2_manager_unregister_availability_callback(camera2_manager_t *manager,
                                                 const camera2_availability_listener_t *listener)
{
    if (!manager || !listener)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera2_extended_availability_listener_t extended = extend(listener);
    return unregister_availability(manager, &extended, false);
}

EXPORT camera2_status_t
camera2_manager_register_extended_availability_callback(camera2_manager_t *manager,
                                                        const camera2_extended_availability_listener_t *listener)
{
    if (!manager || !listener)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return register_availability(manager, listener, true);
}

EXPORT camera2_status_t
camera2_manager_unregister_extended_availability_callback(camera2_manager_t *manager,
                                                          const camera2_extended_availability_listener_t *listener)
{
    if (!manager || !listener)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return unregister_availability(manager, listener, true);
}
