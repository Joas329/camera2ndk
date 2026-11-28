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
