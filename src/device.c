/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_IN_USE == (int)ERROR_CAMERA_IN_USE, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_MAX_CAMERAS_IN_USE == (int)ERROR_MAX_CAMERAS_IN_USE, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_DISABLED == (int)ERROR_CAMERA_DISABLED, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_DEVICE == (int)ERROR_CAMERA_DEVICE, "device error");
_Static_assert((int)CAMERA2_DEVICE_ERROR_CAMERA_SERVICE == (int)ERROR_CAMERA_SERVICE, "device error");

/*************/
/* Callbacks */
/*************/
static void
on_disconnected(void *context,
                ACameraDevice *ndk)
{
    (void)ndk;
    camera2_device_t *device = context;

    if (device->listener.on_disconnected)
        device->listener.on_disconnected(device, device->listener.user_data);
}

static void
on_error(void *context,
         ACameraDevice *ndk,
         int error)
{
    (void)ndk;
    camera2_device_t *device = context;

    if (device->listener.on_error)
        device->listener.on_error(device, (camera2_device_error_t)error, device->listener.user_data);
}

/**********/
/* Device */
/**********/
EXPORT camera_status_t
camera2_manager_open_camera(camera2_manager_t *manager,
                            const char *camera_id,
                            const camera2_device_listener_t *listener,
                            camera2_device_t **device)
{
    if (!manager || !camera_id || !device)
        return ACAMERA_ERROR_INVALID_PARAMETER;

    // Android needs its address as the callbacks' context.
    camera2_device_t *d = calloc(1, sizeof(*d));

    if (!d)
        return ACAMERA_ERROR_NOT_ENOUGH_MEMORY;

    if (listener)
        d->listener = *listener;

    ACameraDevice_StateCallbacks callbacks = {
        .context = d,
        .onDisconnected = on_disconnected,
        .onError = on_error,
    };
    camera_status_t status = ACameraManager_openCamera(manager->ndk, camera_id, &callbacks, &d->ndk);

    if (status != ACAMERA_OK) {
        free(d);
        return status;
    }

    *device = d;
    return ACAMERA_OK;
}

EXPORT camera_status_t
camera2_device_close(camera2_device_t *device)
{
    if (!device)
        return ACAMERA_ERROR_INVALID_PARAMETER;

    // No callbacks arrive after this returns, so freeing is safe.
    camera_status_t status = ACameraDevice_close(device->ndk);
    free(device);
    return status;
}

EXPORT const char *
camera2_device_get_id(const camera2_device_t *device)
{
    if (!device)
        return NULL;

    return ACameraDevice_getId(device->ndk);
}
