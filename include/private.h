#ifndef PRIVATE_H
#define PRIVATE_H

#include "ndk_compat.h"
#include <camera2/camera2.h>
#include <camera/NdkCameraManager.h>
#include <camera/NdkCameraMetadata.h>
#include <media/NdkImageReader.h>
#include <camera/NdkCameraDevice.h>
#include <camera/NdkCaptureRequest.h>
#include <camera/NdkCameraCaptureSession.h>

#define EXPORT __attribute__((visibility("default"))) // Only EXPORT visible

/* The Android libraries functions are forwarded to. */
enum ndk_lib {
    NDK_CAMERA, /* libcamera2ndk.so */
    NDK_MEDIA, /* libmediandk.so */
};

/* Address of `symbol` in the device library `lib`, loading the libraries
 * on first use. NULL if the device does not provide it. */
void *ndk_symbol(enum ndk_lib lib, const char *symbol);

// Define an exported function that forwards to the device's NDK, or returns "fail" if the device does not provide it.
#define FORWARD(lib, ret, fail, name, params, args) \
    EXPORT ret name params \
    { \
        static __typeof__(&name) fn; \
        if (!fn) \
            fn = (__typeof__(&name))ndk_symbol(lib, #name); \
        if (!fn) \
            return fail; \
        return fn args; \
    }

// Same for functions returning void: a missing one does nothing.
#define FORWARD_VOID(lib, name, params, args) \
    EXPORT void name params \
    { \
        static __typeof__(&name) fn; \
        if (!fn) \
            fn = (__typeof__(&name))ndk_symbol(lib, #name); \
        if (fn) \
            fn args; \
    }

struct camera2_manager {
    ACameraManager *ndk;
};

struct camera2_metadata {
    ACameraMetadata *ndk;
};

struct camera2_device {
    ACameraDevice *ndk;
    camera2_device_listener_t listener;
};

struct camera2_request {
    ACaptureRequest *ndk;
};

/**
 * Fill a camera2 entry from Android's. Its data still points into Android's
 * memory.
 *
 * @param entry Entry to fill
 * @param e Android's entry
 */
void
entry_from_ndk(camera2_metadata_entry_t *entry,
               const ACameraMetadata_const_entry *e);

#endif /* PRIVATE_H */