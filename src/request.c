/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

_Static_assert((int)CAMERA2_TEMPLATE_PREVIEW == (int)TEMPLATE_PREVIEW, "template");
_Static_assert((int)CAMERA2_TEMPLATE_STILL_CAPTURE == (int)TEMPLATE_STILL_CAPTURE, "template");
_Static_assert((int)CAMERA2_TEMPLATE_RECORD == (int)TEMPLATE_RECORD, "template");
_Static_assert((int)CAMERA2_TEMPLATE_VIDEO_SNAPSHOT == (int)TEMPLATE_VIDEO_SNAPSHOT, "template");
_Static_assert((int)CAMERA2_TEMPLATE_ZERO_SHUTTER_LAG == (int)TEMPLATE_ZERO_SHUTTER_LAG, "template");
_Static_assert((int)CAMERA2_TEMPLATE_MANUAL == (int)TEMPLATE_MANUAL, "template");

/* Wrap a new Android request. On failure the Android request is freed. */
static camera2_status_t
wrap(ACaptureRequest *ndk,
     camera2_request_t **request)
{
    camera2_request_t *r = calloc(1, sizeof(*r));
    if (!r) {
        ACaptureRequest_free(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }

    r->ndk = ndk;
    *request = r;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_device_create_capture_request(const camera2_device_t *device,
                                      camera2_request_template_t template_id,
                                      camera2_request_t **request)
{
    if (!device || !request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACaptureRequest *ndk = NULL;
    camera_status_t status = ACameraDevice_createCaptureRequest(device->ndk, (ACameraDevice_request_template)template_id, &ndk);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return wrap(ndk, request);
}

EXPORT camera2_status_t
camera2_device_create_capture_request_with_physical_ids(const camera2_device_t *device,
                                                        camera2_request_template_t template_id,
                                                        const camera2_id_list_t *physical_ids,
                                                        camera2_request_t **request)
{
    if (!device || !physical_ids || !request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    /* Android's list type pointing at our strings, only read during the call. */
    ACameraIdList ids = {
        .numCameras = physical_ids->count,
        .cameraIds = (const char **)physical_ids->ids,
    };
    ACaptureRequest *ndk = NULL;
    camera_status_t status = ACameraDevice_createCaptureRequest_withPhysicalIds(device->ndk, (ACameraDevice_request_template)template_id, &ids, &ndk);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return wrap(ndk, request);
}

EXPORT void
camera2_request_destroy(camera2_request_t *request)
{
    if (!request)
        return;

    ACaptureRequest_free(request->ndk);
    free(request);
}

EXPORT camera2_request_t *
camera2_request_copy(const camera2_request_t *request)
{
    if (!request)
        return NULL;

    ACaptureRequest *ndk = ACaptureRequest_copy(request->ndk);
    if (!ndk)
        return NULL;

    camera2_request_t *copy = NULL;
    if (wrap(ndk, &copy) != CAMERA2_OK)
        return NULL;

    return copy;
}

EXPORT camera2_status_t
camera2_request_get_entry(const camera2_request_t *request,
                          uint32_t tag,
                          camera2_metadata_entry_t *entry)
{
    if (!request || !entry)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACameraMetadata_const_entry e;
    camera_status_t status = ACaptureRequest_getConstEntry(request->ndk, tag, &e);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    entry_from_ndk(entry, &e);
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_get_all_tags(const camera2_request_t *request,
                             int32_t *count,
                             const uint32_t **tags)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_getAllTags(request->ndk, count, tags);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_u8(camera2_request_t *request,
                             uint32_t tag,
                             uint32_t count,
                             const uint8_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_u8(request->ndk, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_i32(camera2_request_t *request,
                              uint32_t tag,
                              uint32_t count,
                              const int32_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_i32(request->ndk, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_float(camera2_request_t *request,
                                uint32_t tag,
                                uint32_t count,
                                const float *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_float(request->ndk, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_i64(camera2_request_t *request,
                              uint32_t tag,
                              uint32_t count,
                              const int64_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_i64(request->ndk, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_double(camera2_request_t *request,
                                 uint32_t tag,
                                 uint32_t count,
                                 const double *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_double(request->ndk, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_rational(camera2_request_t *request,
                                   uint32_t tag,
                                   uint32_t count,
                                   const camera2_rational_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_rational(request->ndk, tag, count, (const ACameraMetadata_rational *)data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_user_context(camera2_request_t *request,
                                 void *context)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setUserContext(request->ndk, context);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_get_user_context(const camera2_request_t *request,
                                 void **context)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_getUserContext(request->ndk, context);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_get_entry_physical_camera(const camera2_request_t *request,
                                          const char *physical_id,
                                          uint32_t tag,
                                          camera2_metadata_entry_t *entry)
{
    if (!request || !entry)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACameraMetadata_const_entry e;
    camera_status_t status = ACaptureRequest_getConstEntry_physicalCamera(request->ndk, physical_id, tag, &e);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    entry_from_ndk(entry, &e);
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_physical_camera_u8(camera2_request_t *request,
                                             const char *physical_id,
                                             uint32_t tag,
                                             uint32_t count,
                                             const uint8_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_physicalCamera_u8(request->ndk, physical_id, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_physical_camera_i32(camera2_request_t *request,
                                              const char *physical_id,
                                              uint32_t tag,
                                              uint32_t count,
                                              const int32_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_physicalCamera_i32(request->ndk, physical_id, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_physical_camera_float(camera2_request_t *request,
                                                const char *physical_id,
                                                uint32_t tag,
                                                uint32_t count,
                                                const float *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_physicalCamera_float(request->ndk, physical_id, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_physical_camera_i64(camera2_request_t *request,
                                              const char *physical_id,
                                              uint32_t tag,
                                              uint32_t count,
                                              const int64_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_physicalCamera_i64(request->ndk, physical_id, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_physical_camera_double(camera2_request_t *request,
                                                 const char *physical_id,
                                                 uint32_t tag,
                                                 uint32_t count,
                                                 const double *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_physicalCamera_double(request->ndk, physical_id, tag, count, data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_request_set_entry_physical_camera_rational(camera2_request_t *request,
                                                   const char *physical_id,
                                                   uint32_t tag,
                                                   uint32_t count,
                                                   const camera2_rational_t *data)
{
    if (!request)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera_status_t status = ACaptureRequest_setEntry_physicalCamera_rational(request->ndk, physical_id, tag, count, (const ACameraMetadata_rational *)data);

    if (status != ACAMERA_OK)
        return status_from_camera(status);

    return CAMERA2_OK;
}
