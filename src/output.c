/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"
#include <stdlib.h>

/* Output targets */

EXPORT camera2_status_t
camera2_output_target_new(camera2_window_t *window,
                          camera2_output_target_t **target)
{
    if (!window || !target)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera2_output_target_t *t = calloc(1, sizeof(*t));
    if (!t)
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;

    camera_status_t status = ACameraOutputTarget_create((ANativeWindow *)window, &t->ndk);
    if (status != ACAMERA_OK) {
        free(t);
        return status_from_camera(status);
    }

    *target = t;
    return CAMERA2_OK;
}

EXPORT void
camera2_output_target_destroy(camera2_output_target_t *target)
{
    if (!target)
        return;

    ACameraOutputTarget_free(target->ndk);
    free(target);
}

EXPORT camera2_status_t
camera2_request_add_target(camera2_request_t *request,
                           const camera2_output_target_t *target)
{
    if (!request || !target)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACaptureRequest_addTarget(request->ndk, target->ndk));
}

EXPORT camera2_status_t
camera2_request_remove_target(camera2_request_t *request,
                              const camera2_output_target_t *target)
{
    if (!request || !target)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACaptureRequest_removeTarget(request->ndk, target->ndk));
}

/* Session outputs */

/*
 * Wrap a new Android session output. On failure the Android output is
 * freed.
 */
static camera2_status_t
wrap_output(camera_status_t status,
            ACaptureSessionOutput *ndk,
            camera2_session_output_t **output)
{
    if (status != ACAMERA_OK)
        return status_from_camera(status);

    camera2_session_output_t *o = calloc(1, sizeof(*o));
    if (!o) {
        ACaptureSessionOutput_free(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    o->ndk = ndk;
    *output = o;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_session_output_new(camera2_window_t *window,
                           camera2_session_output_t **output)
{
    if (!window || !output)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACaptureSessionOutput *ndk = NULL;
    camera_status_t status = ACaptureSessionOutput_create((ANativeWindow *)window, &ndk);
    return wrap_output(status, ndk, output);
}

EXPORT camera2_status_t
camera2_session_shared_output_new(camera2_window_t *window,
                                  camera2_session_output_t **output)
{
    if (!window || !output)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACaptureSessionOutput *ndk = NULL;
    camera_status_t status = ACaptureSessionSharedOutput_create((ANativeWindow *)window, &ndk);
    return wrap_output(status, ndk, output);
}

EXPORT camera2_status_t
camera2_session_shared_output_add(camera2_session_output_t *output,
                                  camera2_window_t *window)
{
    if (!output || !window)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACaptureSessionSharedOutput_add(output->ndk, (ANativeWindow *)window));
}

EXPORT camera2_status_t
camera2_session_shared_output_remove(camera2_session_output_t *output,
                                     camera2_window_t *window)
{
    if (!output || !window)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACaptureSessionSharedOutput_remove(output->ndk, (ANativeWindow *)window));
}

EXPORT camera2_status_t
camera2_session_physical_output_new(camera2_window_t *window,
                                    const char *physical_id,
                                    camera2_session_output_t **output)
{
    if (!window || !physical_id || !output)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACaptureSessionOutput *ndk = NULL;
    camera_status_t status = ACaptureSessionPhysicalOutput_create((ANativeWindow *)window, physical_id, &ndk);
    return wrap_output(status, ndk, output);
}

EXPORT void
camera2_session_output_destroy(camera2_session_output_t *output)
{
    if (!output)
        return;

    ACaptureSessionOutput_free(output->ndk);
    free(output);
}

/* Output containers */

EXPORT camera2_status_t
camera2_session_output_container_new(camera2_session_output_container_t **container)
{
    if (!container)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera2_session_output_container_t *c = calloc(1, sizeof(*c));
    if (!c)
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;

    camera_status_t status = ACaptureSessionOutputContainer_create(&c->ndk);
    if (status != ACAMERA_OK) {
        free(c);
        return status_from_camera(status);
    }

    *container = c;
    return CAMERA2_OK;
}

EXPORT void
camera2_session_output_container_destroy(camera2_session_output_container_t *container)
{
    if (!container)
        return;

    ACaptureSessionOutputContainer_free(container->ndk);
    free(container);
}

EXPORT camera2_status_t
camera2_session_output_container_add(camera2_session_output_container_t *container,
                                     const camera2_session_output_t *output)
{
    if (!container || !output)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACaptureSessionOutputContainer_add(container->ndk, output->ndk));
}

EXPORT camera2_status_t
camera2_session_output_container_remove(camera2_session_output_container_t *container,
                                        const camera2_session_output_t *output)
{
    if (!container || !output)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACaptureSessionOutputContainer_remove(container->ndk, output->ndk));
}
