/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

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

FORWARD_VOID(NDK_MEDIA,
        AImageReader_delete,
        (AImageReader *reader),
        (reader))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_getWindow,
        (AImageReader *reader, ANativeWindow **window),
        (reader, window))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_getWidth,
        (const AImageReader *reader, int32_t *width),
        (reader, width))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_getHeight,
        (const AImageReader *reader, int32_t *height),
        (reader, height))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_getFormat,
        (const AImageReader *reader, int32_t *format),
        (reader, format))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_getMaxImages,
        (const AImageReader *reader, int32_t *maxImages),
        (reader, maxImages))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_acquireNextImage,
        (AImageReader *reader, AImage **image),
        (reader, image))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_acquireLatestImage,
        (AImageReader *reader, AImage **image),
        (reader, image))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_setImageListener,
        (AImageReader *reader, AImageReader_ImageListener *listener),
        (reader, listener))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_newWithUsage,
        (int32_t width, int32_t height, int32_t format, uint64_t usage, int32_t maxImages, AImageReader **reader),
        (width, height, format, usage, maxImages, reader))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_newWithDataSpace,
        (int32_t width, int32_t height, uint64_t usage, int32_t maxImages, uint32_t hardwareBufferFormat, int32_t dataSpace, AImageReader **reader),
        (width, height, usage, maxImages, hardwareBufferFormat, dataSpace, reader))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_acquireNextImageAsync,
        (AImageReader *reader, AImage **image, int *acquireFenceFd),
        (reader, image, acquireFenceFd))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_acquireLatestImageAsync,
        (AImageReader *reader, AImage **image, int *acquireFenceFd),
        (reader, image, acquireFenceFd))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImageReader_setBufferRemovedListener,
        (AImageReader *reader, AImageReader_BufferRemovedListener *listener),
        (reader, listener))

/* media/NdkImage.h */
FORWARD_VOID(NDK_MEDIA,
        AImage_delete,
        (AImage *image),
        (image))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getWidth,
        (const AImage *image, int32_t *width),
        (image, width))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getHeight,
        (const AImage *image, int32_t *height),
        (image, height))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getFormat,
        (const AImage *image, int32_t *format),
        (image, format))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getCropRect,
        (const AImage *image, AImageCropRect *rect),
        (image, rect))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getTimestamp,
        (const AImage *image, int64_t *timestampNs),
        (image, timestampNs))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getNumberOfPlanes,
        (const AImage *image, int32_t *numPlanes),
        (image, numPlanes))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getPlanePixelStride,
        (const AImage *image, int planeIdx, int32_t *pixelStride),
        (image, planeIdx, pixelStride))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getPlaneRowStride,
        (const AImage *image, int planeIdx, int32_t *rowStride),
        (image, planeIdx, rowStride))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getPlaneData,
        (const AImage *image, int planeIdx, uint8_t **data, int *dataLength),
        (image, planeIdx, data, dataLength))

FORWARD_VOID(NDK_MEDIA,
        AImage_deleteAsync,
        (AImage *image, int releaseFenceFd),
        (image, releaseFenceFd))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getHardwareBuffer,
        (const AImage *image, AHardwareBuffer **buffer),
        (image, buffer))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AImage_getDataSpace,
        (const AImage *image, int32_t *dataSpace),
        (image, dataSpace))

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

/* media/NdkMediaFormat.h */
FORWARD(NDK_MEDIA, AMediaFormat *, NULL,
        AMediaFormat_new,
        (void),
        ())

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaFormat_delete,
        (AMediaFormat *format),
        (format))

FORWARD(NDK_MEDIA, const char *, NULL,
        AMediaFormat_toString,
        (AMediaFormat *format),
        (format))

FORWARD(NDK_MEDIA, bool, false,
        AMediaFormat_getInt32,
        (AMediaFormat *format, const char *name, int32_t *out),
        (format, name, out))

FORWARD_VOID(NDK_MEDIA,
        AMediaFormat_setInt32,
        (AMediaFormat *format, const char *name, int32_t value),
        (format, name, value))

FORWARD_VOID(NDK_MEDIA,
        AMediaFormat_setString,
        (AMediaFormat *format, const char *name, const char *value),
        (format, name, value))

/* media/NdkMediaCodec.h */
FORWARD(NDK_MEDIA, AMediaCodec *, NULL,
        AMediaCodec_createEncoderByType,
        (const char *mime_type),
        (mime_type))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_delete,
        (AMediaCodec *codec),
        (codec))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_configure,
        (AMediaCodec *codec, const AMediaFormat *format, ANativeWindow *surface, AMediaCrypto *crypto, uint32_t flags),
        (codec, format, surface, crypto, flags))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_start,
        (AMediaCodec *codec),
        (codec))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_stop,
        (AMediaCodec *codec),
        (codec))

FORWARD(NDK_MEDIA, ssize_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_dequeueInputBuffer,
        (AMediaCodec *codec, int64_t timeoutUs),
        (codec, timeoutUs))

FORWARD(NDK_MEDIA, uint8_t *, NULL,
        AMediaCodec_getInputBuffer,
        (AMediaCodec *codec, size_t idx, size_t *out_size),
        (codec, idx, out_size))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_queueInputBuffer,
        (AMediaCodec *codec, size_t idx, off_t offset, size_t size, uint64_t time, uint32_t flags),
        (codec, idx, offset, size, time, flags))

FORWARD(NDK_MEDIA, uint8_t *, NULL,
        AMediaCodec_getOutputBuffer,
        (AMediaCodec *codec, size_t idx, size_t *out_size),
        (codec, idx, out_size))

FORWARD(NDK_MEDIA, ssize_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_dequeueOutputBuffer,
        (AMediaCodec *codec, AMediaCodecBufferInfo *info, int64_t timeoutUs),
        (codec, info, timeoutUs))

FORWARD(NDK_MEDIA, AMediaFormat *, NULL,
        AMediaCodec_getOutputFormat,
        (AMediaCodec *codec),
        (codec))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_releaseOutputBuffer,
        (AMediaCodec *codec, size_t idx, bool render),
        (codec, idx, render))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_createInputSurface,
        (AMediaCodec *mData, ANativeWindow **surface),
        (mData, surface))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_createPersistentInputSurface,
        (ANativeWindow **surface),
        (surface))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_setInputSurface,
        (AMediaCodec *mData, ANativeWindow *surface),
        (mData, surface))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaCodec_signalEndOfInputStream,
        (AMediaCodec *mData),
        (mData))

/* media/NdkMediaMuxer.h */
FORWARD(NDK_MEDIA, AMediaMuxer *, NULL,
        AMediaMuxer_new,
        (int fd, OutputFormat format),
        (fd, format))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaMuxer_delete,
        (AMediaMuxer *muxer),
        (muxer))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaMuxer_setOrientationHint,
        (AMediaMuxer *muxer, int degrees),
        (muxer, degrees))

FORWARD(NDK_MEDIA, ssize_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaMuxer_addTrack,
        (AMediaMuxer *muxer, const AMediaFormat *format),
        (muxer, format))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaMuxer_start,
        (AMediaMuxer *muxer),
        (muxer))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaMuxer_stop,
        (AMediaMuxer *muxer),
        (muxer))

FORWARD(NDK_MEDIA, media_status_t, AMEDIA_ERROR_UNSUPPORTED,
        AMediaMuxer_writeSampleData,
        (AMediaMuxer *muxer, size_t trackIdx, const uint8_t *data, const AMediaCodecBufferInfo *info),
        (muxer, trackIdx, data, info))

/* android/native_window.h */
FORWARD_VOID(NDK_NATIVEWINDOW,
        ANativeWindow_release,
        (ANativeWindow *window),
        (window))

/* android/hardware_buffer.h */
FORWARD_VOID(NDK_NATIVEWINDOW,
        AHardwareBuffer_describe,
        (const AHardwareBuffer *buffer, AHardwareBuffer_Desc *outDesc),
        (buffer, outDesc))

FORWARD(NDK_NATIVEWINDOW, int, -1,
        AHardwareBuffer_lockPlanes,
        (AHardwareBuffer *buffer, uint64_t usage, int32_t fence, const ARect *rect, AHardwareBuffer_Planes *outPlanes),
        (buffer, usage, fence, rect, outPlanes))

FORWARD(NDK_NATIVEWINDOW, int, -1,
        AHardwareBuffer_unlock,
        (AHardwareBuffer *buffer, int32_t *fence),
        (buffer, fence))

FORWARD(NDK_NATIVEWINDOW, const native_handle_t *, NULL,
        AHardwareBuffer_getNativeHandle,
        (const AHardwareBuffer *buffer),
        (buffer))
