/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include "private.h"

#include <stdlib.h>

_Static_assert((int)CAMERA2_CAPTURE_FAILURE_REASON_FLUSHED == (int)CAPTURE_FAILURE_REASON_FLUSHED, "failure reason");
_Static_assert((int)CAMERA2_CAPTURE_FAILURE_REASON_ERROR == (int)CAPTURE_FAILURE_REASON_ERROR, "failure reason");
_Static_assert(CAMERA2_CAPTURE_SEQUENCE_ID_NONE == CAPTURE_SEQUENCE_ID_NONE, "sequence id");

/* State callbacks */

/* Android calls these with the camera2_session_t as context. */
static void
on_closed(void *context,
          ACameraCaptureSession *ndk)
{
    (void)ndk;
    camera2_session_t *session = context;

    if (session->listener.on_closed)
        session->listener.on_closed(session, session->listener.user_data);

    /* Android frees its session after this callback, ours goes with it. */
    free(session);
}

static void
on_ready(void *context,
         ACameraCaptureSession *ndk)
{
    (void)ndk;
    camera2_session_t *session = context;

    if (session->listener.on_ready)
        session->listener.on_ready(session, session->listener.user_data);
}

static void
on_active(void *context,
          ACameraCaptureSession *ndk)
{
    (void)ndk;
    camera2_session_t *session = context;

    if (session->listener.on_active)
        session->listener.on_active(session, session->listener.user_data);
}

static void
on_window_prepared(void *context,
                   ANativeWindow *window,
                   ACameraCaptureSession *ndk)
{
    (void)ndk;
    camera2_session_t *session = context;

    if (session->window_prepared)
        session->window_prepared(session, (camera2_window_t *)window, session->window_prepared_user_data);
}

/* Capture callbacks */

/*
 * One submitted capture sequence: the context Android passes to its capture
 * callbacks. Freed when the sequence completes or is aborted, which are the
 * last callbacks of a sequence.
 */
struct capture {
    camera2_session_t *session;
    camera2_capture_listener_t listener;
};

/*
 * Android passes its own request and result to the callbacks. The
 * camera2_request_t and camera2_metadata_t handed to the application wrap
 * them on the stack, so they are valid only during the callback.
 */
#define REQUEST(p) (camera2_request_t) { .ndk = (ACaptureRequest *)(p) }
#define METADATA(p) (camera2_metadata_t) { .ndk = (ACameraMetadata *)(p) }

static void
on_capture_started(void *context,
                   ACameraCaptureSession *ndk,
                   const ACaptureRequest *request,
                   int64_t timestamp)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_started) {
        camera2_request_t r = REQUEST(request);
        c->listener.on_started(c->session, &r, timestamp, -1, c->listener.user_data);
    }
}

static void
on_capture_started_v2(void *context,
                      ACameraCaptureSession *ndk,
                      const ACaptureRequest *request,
                      int64_t timestamp,
                      int64_t frame_number)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_started) {
        camera2_request_t r = REQUEST(request);
        c->listener.on_started(c->session, &r, timestamp, frame_number, c->listener.user_data);
    }
}

static void
on_capture_progressed(void *context,
                      ACameraCaptureSession *ndk,
                      ACaptureRequest *request,
                      const ACameraMetadata *result)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_progressed) {
        camera2_request_t r = REQUEST(request);
        camera2_metadata_t m = METADATA(result);
        c->listener.on_progressed(c->session, &r, &m, c->listener.user_data);
    }
}

static void
on_capture_completed(void *context,
                     ACameraCaptureSession *ndk,
                     ACaptureRequest *request,
                     const ACameraMetadata *result)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_completed) {
        camera2_request_t r = REQUEST(request);
        camera2_metadata_t m = METADATA(result);
        c->listener.on_completed(c->session, &r, &m, c->listener.user_data);
    }
}

static void
on_logical_capture_completed(void *context,
                             ACameraCaptureSession *ndk,
                             ACaptureRequest *request,
                             const ACameraMetadata *result,
                             size_t physical_count,
                             const char **physical_ids,
                             const ACameraMetadata **physical_results)
{
    (void)ndk;
    struct capture *c = context;

    if (!c->listener.on_logical_completed)
        return;

    size_t n = physical_count ? physical_count : 1;
    camera2_metadata_t physical[n];
    const camera2_metadata_t *physical_pointers[n];
    for (size_t i = 0; i < physical_count; i++) {
        physical[i] = METADATA(physical_results[i]);
        physical_pointers[i] = &physical[i];
    }

    camera2_request_t r = REQUEST(request);
    camera2_metadata_t m = METADATA(result);
    c->listener.on_logical_completed(c->session, &r, &m, physical_count, physical_ids,
                                     physical_pointers, c->listener.user_data);
}

static void
report_failure(struct capture *c,
               ACaptureRequest *request,
               const ACameraCaptureFailure *failure,
               const char *physical_camera_id)
{
    if (!c->listener.on_failed)
        return;

    camera2_capture_failure_t f = {
        .frame_number = failure->frameNumber,
        .reason = (camera2_capture_failure_reason_t)failure->reason,
        .sequence_id = failure->sequenceId,
        .was_image_captured = failure->wasImageCaptured,
        .physical_camera_id = physical_camera_id,
    };
    camera2_request_t r = REQUEST(request);
    c->listener.on_failed(c->session, &r, &f, c->listener.user_data);
}

static void
on_capture_failed(void *context,
                  ACameraCaptureSession *ndk,
                  ACaptureRequest *request,
                  ACameraCaptureFailure *failure)
{
    (void)ndk;
    report_failure(context, request, failure, NULL);
}

static void
on_logical_capture_failed(void *context,
                          ACameraCaptureSession *ndk,
                          ACaptureRequest *request,
                          ALogicalCameraCaptureFailure *failure)
{
    (void)ndk;
    report_failure(context, request, &failure->captureFailure, failure->physicalCameraId);
}

static void
on_capture_sequence_completed(void *context,
                              ACameraCaptureSession *ndk,
                              int sequence_id,
                              int64_t frame_number)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_sequence_completed)
        c->listener.on_sequence_completed(c->session, sequence_id, frame_number, c->listener.user_data);
    free(c);
}

static void
on_capture_sequence_aborted(void *context,
                            ACameraCaptureSession *ndk,
                            int sequence_id)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_sequence_aborted)
        c->listener.on_sequence_aborted(c->session, sequence_id, c->listener.user_data);
    free(c);
}

static void
on_capture_buffer_lost(void *context,
                       ACameraCaptureSession *ndk,
                       ACaptureRequest *request,
                       ANativeWindow *window,
                       int64_t frame_number)
{
    (void)ndk;
    struct capture *c = context;

    if (c->listener.on_buffer_lost) {
        camera2_request_t r = REQUEST(request);
        c->listener.on_buffer_lost(c->session, &r, (camera2_window_t *)window, frame_number,
                                   c->listener.user_data);
    }
}

/* The four kinds of Android capture callbacks. */
enum flavour {
    PLAIN,
    LOGICAL,
    PLAIN_V2,
    LOGICAL_V2,
};

/*
 * Submit requests with the Android capture function of a flavour, once or
 * repeating. Each flavour has its own callbacks struct, all of them get
 * the same trampolines.
 */
static camera2_status_t
submit(camera2_session_t *session,
       const camera2_capture_listener_t *listener,
       int count,
       camera2_request_t **requests,
       int *sequence_id,
       enum flavour flavour,
       bool repeating)
{
    if (!session || count < 1 || !requests)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACaptureRequest **ndk = calloc(count, sizeof(*ndk));
    if (!ndk)
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;

    for (int i = 0; i < count; i++) {
        if (!requests[i]) {
            free(ndk);
            return CAMERA2_ERROR_INVALID_PARAMETER;
        }
        ndk[i] = requests[i]->ndk;
    }

    struct capture *c = calloc(1, sizeof(*c));
    if (!c) {
        free(ndk);
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;
    }
    c->session = session;
    if (listener)
        c->listener = *listener;

    /* Android copies the callbacks struct, so it can live on the stack. */
    int id = CAPTURE_SEQUENCE_ID_NONE;
    camera_status_t status = ACAMERA_ERROR_INVALID_PARAMETER;

    switch (flavour) {
    case PLAIN: {
        ACameraCaptureSession_captureCallbacks cb = {
            .context = c,
            .onCaptureStarted = on_capture_started,
            .onCaptureProgressed = on_capture_progressed,
            .onCaptureCompleted = on_capture_completed,
            .onCaptureFailed = on_capture_failed,
            .onCaptureSequenceCompleted = on_capture_sequence_completed,
            .onCaptureSequenceAborted = on_capture_sequence_aborted,
            .onCaptureBufferLost = on_capture_buffer_lost,
        };
        status = repeating ?
            ACameraCaptureSession_setRepeatingRequest(session->ndk, &cb, count, ndk, &id) :
            ACameraCaptureSession_capture(session->ndk, &cb, count, ndk, &id);
        break;
    }
    case LOGICAL: {
        ACameraCaptureSession_logicalCamera_captureCallbacks cb = {
            .context = c,
            .onCaptureStarted = on_capture_started,
            .onCaptureProgressed = on_capture_progressed,
            .onLogicalCameraCaptureCompleted = on_logical_capture_completed,
            .onLogicalCameraCaptureFailed = on_logical_capture_failed,
            .onCaptureSequenceCompleted = on_capture_sequence_completed,
            .onCaptureSequenceAborted = on_capture_sequence_aborted,
            .onCaptureBufferLost = on_capture_buffer_lost,
        };
        status = repeating ?
            ACameraCaptureSession_logicalCamera_setRepeatingRequest(session->ndk, &cb, count, ndk, &id) :
            ACameraCaptureSession_logicalCamera_capture(session->ndk, &cb, count, ndk, &id);
        break;
    }
    case PLAIN_V2: {
        ACameraCaptureSession_captureCallbacksV2 cb = {
            .context = c,
            .onCaptureStarted = on_capture_started_v2,
            .onCaptureProgressed = on_capture_progressed,
            .onCaptureCompleted = on_capture_completed,
            .onCaptureFailed = on_capture_failed,
            .onCaptureSequenceCompleted = on_capture_sequence_completed,
            .onCaptureSequenceAborted = on_capture_sequence_aborted,
            .onCaptureBufferLost = on_capture_buffer_lost,
        };
        status = repeating ?
            ACameraCaptureSession_setRepeatingRequestV2(session->ndk, &cb, count, ndk, &id) :
            ACameraCaptureSession_captureV2(session->ndk, &cb, count, ndk, &id);
        break;
    }
    case LOGICAL_V2: {
        ACameraCaptureSession_logicalCamera_captureCallbacksV2 cb = {
            .context = c,
            .onCaptureStarted = on_capture_started_v2,
            .onCaptureProgressed = on_capture_progressed,
            .onLogicalCameraCaptureCompleted = on_logical_capture_completed,
            .onLogicalCameraCaptureFailed = on_logical_capture_failed,
            .onCaptureSequenceCompleted = on_capture_sequence_completed,
            .onCaptureSequenceAborted = on_capture_sequence_aborted,
            .onCaptureBufferLost = on_capture_buffer_lost,
        };
        status = repeating ?
            ACameraCaptureSession_logicalCamera_setRepeatingRequestV2(session->ndk, &cb, count, ndk, &id) :
            ACameraCaptureSession_logicalCamera_captureV2(session->ndk, &cb, count, ndk, &id);
        break;
    }
    }

    free(ndk);

    /* Nothing was submitted, so no callback will free it. */
    if (status != ACAMERA_OK) {
        free(c);
        return status_from_camera(status);
    }

    if (sequence_id)
        *sequence_id = id;
    return CAMERA2_OK;
}

/* Creation */

static camera2_status_t
create_session(camera2_device_t *device,
               const camera2_session_output_container_t *outputs,
               const camera2_request_t *parameters,
               const camera2_session_listener_t *listener,
               camera2_session_t **session)
{
    if (!device || !outputs || !session)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    camera2_session_t *s = calloc(1, sizeof(*s));
    if (!s)
        return CAMERA2_ERROR_NOT_ENOUGH_MEMORY;

    s->device = device;
    if (listener)
        s->listener = *listener;

    ACameraCaptureSession_stateCallbacks callbacks = {
        .context = s,
        .onClosed = on_closed,
        .onReady = on_ready,
        .onActive = on_active,
    };
    camera_status_t status;
    if (parameters)
        status = ACameraDevice_createCaptureSessionWithSessionParameters(device->ndk, outputs->ndk, parameters->ndk,
                                                                         &callbacks, &s->ndk);
    else
        status = ACameraDevice_createCaptureSession(device->ndk, outputs->ndk, &callbacks, &s->ndk);

    if (status != ACAMERA_OK) {
        free(s);
        return status_from_camera(status);
    }

    *session = s;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_device_create_capture_session(camera2_device_t *device,
                                      const camera2_session_output_container_t *outputs,
                                      const camera2_session_listener_t *listener,
                                      camera2_session_t **session)
{
    return create_session(device, outputs, NULL, listener, session);
}

EXPORT camera2_status_t
camera2_device_create_capture_session_with_session_parameters(camera2_device_t *device,
                                                              const camera2_session_output_container_t *outputs,
                                                              const camera2_request_t *parameters,
                                                              const camera2_session_listener_t *listener,
                                                              camera2_session_t **session)
{
    if (!parameters)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return create_session(device, outputs, parameters, listener, session);
}

EXPORT camera2_status_t
camera2_device_is_session_configuration_supported(const camera2_device_t *device,
                                                  const camera2_session_output_container_t *outputs)
{
    if (!device || !outputs)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACameraDevice_isSessionConfigurationSupported(device->ndk, outputs->ndk));
}

/* Session */

EXPORT void
camera2_session_close(camera2_session_t *session)
{
    if (!session)
        return;

    /* The wrapper is freed in on_closed, once Android is done with it. */
    ACameraCaptureSession_close(session->ndk);
}

EXPORT camera2_status_t
camera2_session_get_device(camera2_session_t *session,
                           camera2_device_t **device)
{
    if (!session || !device)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    ACameraDevice *ndk = NULL;
    camera_status_t status = ACameraCaptureSession_getDevice(session->ndk, &ndk);
    if (status != ACAMERA_OK)
        return status_from_camera(status);

    *device = session->device;
    return CAMERA2_OK;
}

EXPORT camera2_status_t
camera2_session_capture(camera2_session_t *session,
                        const camera2_capture_listener_t *listener,
                        int count,
                        camera2_request_t **requests,
                        int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, PLAIN, false);
}

EXPORT camera2_status_t
camera2_session_set_repeating_request(camera2_session_t *session,
                                      const camera2_capture_listener_t *listener,
                                      int count,
                                      camera2_request_t **requests,
                                      int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, PLAIN, true);
}

EXPORT camera2_status_t
camera2_session_stop_repeating(camera2_session_t *session)
{
    if (!session)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACameraCaptureSession_stopRepeating(session->ndk));
}

EXPORT camera2_status_t
camera2_session_abort_captures(camera2_session_t *session)
{
    if (!session)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACameraCaptureSession_abortCaptures(session->ndk));
}

EXPORT camera2_status_t
camera2_session_update_shared_output(camera2_session_t *session,
                                     camera2_session_output_t *output)
{
    if (!session || !output)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACameraCaptureSession_updateSharedOutput(session->ndk, output->ndk));
}

EXPORT camera2_status_t
camera2_session_logical_camera_capture(camera2_session_t *session,
                                       const camera2_capture_listener_t *listener,
                                       int count,
                                       camera2_request_t **requests,
                                       int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, LOGICAL, false);
}

EXPORT camera2_status_t
camera2_session_logical_camera_set_repeating_request(camera2_session_t *session,
                                                     const camera2_capture_listener_t *listener,
                                                     int count,
                                                     camera2_request_t **requests,
                                                     int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, LOGICAL, true);
}

EXPORT camera2_status_t
camera2_session_capture_v2(camera2_session_t *session,
                           const camera2_capture_listener_t *listener,
                           int count,
                           camera2_request_t **requests,
                           int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, PLAIN_V2, false);
}

EXPORT camera2_status_t
camera2_session_set_repeating_request_v2(camera2_session_t *session,
                                         const camera2_capture_listener_t *listener,
                                         int count,
                                         camera2_request_t **requests,
                                         int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, PLAIN_V2, true);
}

EXPORT camera2_status_t
camera2_session_logical_camera_capture_v2(camera2_session_t *session,
                                          const camera2_capture_listener_t *listener,
                                          int count,
                                          camera2_request_t **requests,
                                          int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, LOGICAL_V2, false);
}

EXPORT camera2_status_t
camera2_session_logical_camera_set_repeating_request_v2(camera2_session_t *session,
                                                        const camera2_capture_listener_t *listener,
                                                        int count,
                                                        camera2_request_t **requests,
                                                        int *sequence_id)
{
    return submit(session, listener, count, requests, sequence_id, LOGICAL_V2, true);
}

EXPORT camera2_status_t
camera2_session_set_window_prepared_callback(camera2_session_t *session,
                                             void *user_data,
                                             camera2_window_prepared_callback_t callback)
{
    if (!session)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    session->window_prepared = callback;
    session->window_prepared_user_data = user_data;
    camera_status_t status = ACameraCaptureSession_setWindowPreparedCallback(session->ndk, session,
                                                                             callback ? on_window_prepared : NULL);
    return status_from_camera(status);
}

EXPORT camera2_status_t
camera2_session_prepare_window(camera2_session_t *session,
                               camera2_window_t *window)
{
    if (!session || !window)
        return CAMERA2_ERROR_INVALID_PARAMETER;

    return status_from_camera(ACameraCaptureSession_prepareWindow(session->ndk, (ANativeWindow *)window));
}
