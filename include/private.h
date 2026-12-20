/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#ifndef PRIVATE_H
#define PRIVATE_H

#include "ndk_compat.h"
#include <camera2/camera2.h>
#include <camera/NdkCameraManager.h>
#include <camera/NdkCameraMetadata.h>
#include <media/NdkImageReader.h>
#include <media/NdkMediaCodec.h>
#include <media/NdkMediaFormat.h>
#include <media/NdkMediaMuxer.h>
#include <camera/NdkCameraDevice.h>
#include <camera/NdkCaptureRequest.h>
#include <camera/NdkCameraCaptureSession.h>
#include <camera/NdkCameraError.h>
#include <media/NdkMediaError.h>
#include <vndk/hardware_buffer.h>

#include <pthread.h>

/* Only functions marked EXPORT are visible outside the library. */
#define EXPORT __attribute__((visibility("default")))

/* The Android libraries functions are forwarded to. */
enum ndk_lib {
    NDK_CAMERA, /* libcamera2ndk.so */
    NDK_MEDIA, /* libmediandk.so */
    NDK_NATIVEWINDOW, /* libnativewindow.so */
};

/**
 * Look up a function in the device's Android libraries, loading the
 * libraries on first use.
 *
 * @param lib Library the function is in
 * @param symbol Name of the function
 * @return Address of the function, or NULL if the device does not provide it
 */
void *
ndk_symbol(enum ndk_lib lib,
           const char *symbol);

/**
 * Define an exported function that forwards to the device's NDK, or returns
 * fail if the device does not provide it. The address is looked up on the
 * first call and kept for later ones.
 *
 * @param lib Library the function is in
 * @param ret Return type
 * @param fail Value returned when the function is missing
 * @param name Name of the Android function
 * @param params Parameter list, in parentheses
 * @param args Argument list passed on, in parentheses
 */
#define FORWARD(lib, ret, fail, name, params, args) \
    ret name params \
    { \
        static __typeof__(&name) fn; \
        if (!fn) \
            fn = (__typeof__(&name))ndk_symbol(lib, #name); \
        if (!fn) \
            return fail; \
        return fn args; \
    }

/**
 * Same as FORWARD() for functions returning void: a missing one does
 * nothing.
 *
 * @param lib Library the function is in
 * @param name Name of the Android function
 * @param params Parameter list, in parentheses
 * @param args Argument list passed on, in parentheses
 */
#define FORWARD_VOID(lib, name, params, args) \
    void name params \
    { \
        static __typeof__(&name) fn; \
        if (!fn) \
            fn = (__typeof__(&name))ndk_symbol(lib, #name); \
        if (fn) \
            fn args; \
    }

struct availability;

struct camera2_manager {
    ACameraManager *ndk;
    pthread_mutex_t lock;
    struct availability *availability;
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

struct camera2_image_reader {
    AImageReader *ndk;
    camera2_image_listener_t image_listener;
    camera2_buffer_removed_listener_t buffer_removed_listener;
};

struct camera2_image {
    AImage *ndk;
};

struct camera2_output_target {
    ACameraOutputTarget *ndk;
};

struct camera2_session_output {
    ACaptureSessionOutput *ndk;
};

struct camera2_session_output_container {
    ACaptureSessionOutputContainer *ndk;
};

struct camera2_media_format {
    AMediaFormat *ndk;
};

struct camera2_codec {
    AMediaCodec *ndk;
};

struct camera2_muxer {
    AMediaMuxer *ndk;
};

struct camera2_session {
    ACameraCaptureSession *ndk;
    camera2_device_t *device;
    camera2_session_listener_t listener;
    camera2_window_prepared_callback_t window_prepared;
    void *window_prepared_user_data;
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

/**
 * Translate an Android camera status to a camera2 status.
 *
 * @param status Status returned by an ACamera* function
 * @return The matching CAMERA2_* value, CAMERA2_ERROR_UNKNOWN if there is none
 */
camera2_status_t
status_from_camera(camera_status_t status);

/**
 * Translate an Android media status to a camera2 status.
 *
 * @param status Status returned by an AImage* function
 * @return The matching CAMERA2_* value, CAMERA2_ERROR_UNKNOWN if there is none
 */
camera2_status_t
status_from_media(media_status_t status);

/**
 * Wrap a media format Android made. On failure Android's format is freed.
 *
 * @param ndk Android's format
 * @param format Return location for the wrapped format
 * @return CAMERA2_OK on success or CAMERA2_ERROR_NOT_ENOUGH_MEMORY
 */
camera2_status_t
media_format_wrap(AMediaFormat *ndk,
                  camera2_media_format_t **format);

#endif /* PRIVATE_H */
