#include "private.h"

/* camera/NdkCameraManager.h */
FORWARD(NDK_CAMERA, ACameraManager *, NULL,
        ACameraManager_create,
        (void),
        ())

FORWARD_VOID(NDK_CAMERA,
        ACameraManager_delete,
        (ACameraManager *manager),
        (manager))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_getCameraIdList,
        (ACameraManager *manager, ACameraIdList **list),
        (manager, list))

FORWARD_VOID(NDK_CAMERA,
        ACameraManager_deleteCameraIdList,
        (ACameraIdList *list),
        (list))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_getCameraCharacteristics,
        (ACameraManager *manager, const char *camera_id, ACameraMetadata **characteristics),
        (manager, camera_id, characteristics))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_registerAvailabilityCallback,
        (ACameraManager *manager, const ACameraManager_AvailabilityCallbacks *callback),
        (manager, callback))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_unregisterAvailabilityCallback,
        (ACameraManager *manager, const ACameraManager_AvailabilityCallbacks *callback),
        (manager, callback))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_openCamera,
        (ACameraManager *manager, const char *cameraId, ACameraDevice_StateCallbacks *callback, ACameraDevice **device),
        (manager, cameraId, callback, device))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_registerExtendedAvailabilityCallback,
        (ACameraManager *manager, const ACameraManager_ExtendedAvailabilityCallbacks *callback),
        (manager, callback))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraManager_unregisterExtendedAvailabilityCallback,
        (ACameraManager *manager, const ACameraManager_ExtendedAvailabilityCallbacks *callback),
        (manager, callback))

/* camera/NdkCameraMetadata.h */
FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraMetadata_getConstEntry,
        (const ACameraMetadata *metadata, uint32_t tag, ACameraMetadata_const_entry *entry),
        (metadata, tag, entry))

FORWARD_VOID(NDK_CAMERA,
        ACameraMetadata_free,
        (ACameraMetadata *metadata),
        (metadata))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraMetadata_getAllTags,
        (const ACameraMetadata *metadata, int32_t *numEntries, const uint32_t **tags),
        (metadata, numEntries, tags))

FORWARD(NDK_CAMERA, ACameraMetadata*, NULL,
        ACameraMetadata_copy,
        (const ACameraMetadata *src),
        (src))

FORWARD(NDK_CAMERA, _Bool, false,
        ACameraMetadata_isLogicalMultiCamera,
        (const ACameraMetadata *staticMetadata, size_t *numPhysicalCameras, const char *const **physicalCameraIds),
        (staticMetadata, numPhysicalCameras, physicalCameraIds))

/* media/NdkImageReader.h */
FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_new,
        (int32_t width, int32_t height, int32_t format, int32_t maxImages, AImageReader **reader),
        (width, height, format, maxImages, reader))

/* camera/NdkCameraDevice.h */
FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraDevice_close,
        (ACameraDevice *device),
        (device))

FORWARD(NDK_CAMERA, const char *, NULL,
        ACameraDevice_getId,
        (const ACameraDevice *device),
        (device))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraDevice_createCaptureRequest,
        (const ACameraDevice *device, ACameraDevice_request_template templateId, ACaptureRequest **request),
        (device, templateId, request))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionOutputContainer_create,
        (ACaptureSessionOutputContainer **container),
        (container))

FORWARD_VOID(NDK_CAMERA,
        ACaptureSessionOutputContainer_free,
        (ACaptureSessionOutputContainer *container),
        (container))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionOutput_create,
        (ANativeWindow *anw, ACaptureSessionOutput **output),
        (anw, output))

FORWARD_VOID(NDK_CAMERA,
        ACaptureSessionOutput_free,
        (ACaptureSessionOutput *output),
        (output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionOutputContainer_add,
        (ACaptureSessionOutputContainer *container, const ACaptureSessionOutput *output),
        (container, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionOutputContainer_remove,
        (ACaptureSessionOutputContainer *container, const ACaptureSessionOutput *output),
        (container, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraDevice_createCaptureSession,
        (ACameraDevice *device, const ACaptureSessionOutputContainer *outputs, const ACameraCaptureSession_stateCallbacks *callbacks, ACameraCaptureSession **session),
        (device, outputs, callbacks, session))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionSharedOutput_create,
        (ANativeWindow *anw, ACaptureSessionOutput **output),
        (anw, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionSharedOutput_add,
        (ACaptureSessionOutput *output, ANativeWindow *anw),
        (output, anw))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionSharedOutput_remove,
        (ACaptureSessionOutput *output, ANativeWindow *anw),
        (output, anw))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraDevice_createCaptureSessionWithSessionParameters,
        (ACameraDevice *device, const ACaptureSessionOutputContainer *outputs, const ACaptureRequest *sessionParameters, const ACameraCaptureSession_stateCallbacks *callbacks, ACameraCaptureSession **session),
        (device, outputs, sessionParameters, callbacks, session))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureSessionPhysicalOutput_create,
        (ANativeWindow *anw, const char *physicalId, ACaptureSessionOutput **output),
        (anw, physicalId, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraDevice_createCaptureRequest_withPhysicalIds,
        (const ACameraDevice *device, ACameraDevice_request_template templateId, const ACameraIdList *physicalIdList, ACaptureRequest **request),
        (device, templateId, physicalIdList, request))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraDevice_isSessionConfigurationSupported,
        (const ACameraDevice *device, const ACaptureSessionOutputContainer *sessionOutputContainer),
        (device, sessionOutputContainer))

/* camera/NdkCaptureRequest.h */
FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraOutputTarget_create,
        (ANativeWindow *window, ACameraOutputTarget **output),
        (window, output))

FORWARD_VOID(NDK_CAMERA,
        ACameraOutputTarget_free,
        (ACameraOutputTarget *output),
        (output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_addTarget,
        (ACaptureRequest *request, const ACameraOutputTarget *output),
        (request, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_removeTarget,
        (ACaptureRequest *request, const ACameraOutputTarget *output),
        (request, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_getConstEntry,
        (const ACaptureRequest *request, uint32_t tag, ACameraMetadata_const_entry *entry),
        (request, tag, entry))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_getAllTags,
        (const ACaptureRequest *request, int32_t *numTags, const uint32_t **tags),
        (request, numTags, tags))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_u8,
        (ACaptureRequest *request, uint32_t tag, uint32_t count, const uint8_t *data),
        (request, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_i32,
        (ACaptureRequest *request, uint32_t tag, uint32_t count, const int32_t *data),
        (request, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_float,
        (ACaptureRequest *request, uint32_t tag, uint32_t count, const float *data),
        (request, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_i64,
        (ACaptureRequest *request, uint32_t tag, uint32_t count, const int64_t *data),
        (request, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_double,
        (ACaptureRequest *request, uint32_t tag, uint32_t count, const double *data),
        (request, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_rational,
        (ACaptureRequest *request, uint32_t tag, uint32_t count, const ACameraMetadata_rational *data),
        (request, tag, count, data))

FORWARD_VOID(NDK_CAMERA,
        ACaptureRequest_free,
        (ACaptureRequest *request),
        (request))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setUserContext,
        (ACaptureRequest *request, void *context),
        (request, context))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_getUserContext,
        (const ACaptureRequest *request, void **context),
        (request, context))

FORWARD(NDK_CAMERA, ACaptureRequest*, NULL,
        ACaptureRequest_copy,
        (const ACaptureRequest *src),
        (src))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_getConstEntry_physicalCamera,
        (const ACaptureRequest *request, const char *physicalId, uint32_t tag, ACameraMetadata_const_entry *entry),
        (request, physicalId, tag, entry))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_physicalCamera_u8,
        (ACaptureRequest *request, const char *physicalId, uint32_t tag, uint32_t count, const uint8_t *data),
        (request, physicalId, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_physicalCamera_i32,
        (ACaptureRequest *request, const char *physicalId, uint32_t tag, uint32_t count, const int32_t *data),
        (request, physicalId, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_physicalCamera_float,
        (ACaptureRequest *request, const char *physicalId, uint32_t tag, uint32_t count, const float *data),
        (request, physicalId, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_physicalCamera_i64,
        (ACaptureRequest *request, const char *physicalId, uint32_t tag, uint32_t count, const int64_t *data),
        (request, physicalId, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_physicalCamera_double,
        (ACaptureRequest *request, const char *physicalId, uint32_t tag, uint32_t count, const double *data),
        (request, physicalId, tag, count, data))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACaptureRequest_setEntry_physicalCamera_rational,
        (ACaptureRequest *request, const char *physicalId, uint32_t tag, uint32_t count, const ACameraMetadata_rational *data),
        (request, physicalId, tag, count, data))

/* camera/NdkCameraCaptureSession.h */
FORWARD_VOID(NDK_CAMERA,
        ACameraCaptureSession_close,
        (ACameraCaptureSession *session),
        (session))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_getDevice,
        (ACameraCaptureSession *session, ACameraDevice **device),
        (session, device))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_capture,
        (ACameraCaptureSession *session, ACameraCaptureSession_captureCallbacks *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_setRepeatingRequest,
        (ACameraCaptureSession *session, ACameraCaptureSession_captureCallbacks *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_stopRepeating,
        (ACameraCaptureSession *session),
        (session))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_abortCaptures,
        (ACameraCaptureSession *session),
        (session))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_updateSharedOutput,
        (ACameraCaptureSession *session, ACaptureSessionOutput *output),
        (session, output))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_logicalCamera_capture,
        (ACameraCaptureSession *session, ACameraCaptureSession_logicalCamera_captureCallbacks *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_logicalCamera_setRepeatingRequest,
        (ACameraCaptureSession *session, ACameraCaptureSession_logicalCamera_captureCallbacks *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_captureV2,
        (ACameraCaptureSession *session, ACameraCaptureSession_captureCallbacksV2 *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_setRepeatingRequestV2,
        (ACameraCaptureSession *session, ACameraCaptureSession_captureCallbacksV2 *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_logicalCamera_captureV2,
        (ACameraCaptureSession *session, ACameraCaptureSession_logicalCamera_captureCallbacksV2 *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_logicalCamera_setRepeatingRequestV2,
        (ACameraCaptureSession *session, ACameraCaptureSession_logicalCamera_captureCallbacksV2 *callbacks, int numRequests, ACaptureRequest **requests, int *captureSequenceId),
        (session, callbacks, numRequests, requests, captureSequenceId))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_setWindowPreparedCallback,
        (ACameraCaptureSession *session, void *context, ACameraCaptureSession_prepareCallback callback),
        (session, context, callback))

FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraCaptureSession_prepareWindow,
        (ACameraCaptureSession *session, ANativeWindow *window),
        (session, window))