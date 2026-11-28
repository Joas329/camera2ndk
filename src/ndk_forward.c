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

/* camera/NdkCameraMetadata.h */
FORWARD(NDK_CAMERA, camera_status_t, ACAMERA_ERROR_UNSUPPORTED_OPERATION,
        ACameraMetadata_getConstEntry,
        (const ACameraMetadata *metadata, uint32_t tag, ACameraMetadata_const_entry *entry),
        (metadata, tag, entry))

FORWARD_VOID(NDK_CAMERA,
        ACameraMetadata_free,
        (ACameraMetadata *metadata),
        (metadata))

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