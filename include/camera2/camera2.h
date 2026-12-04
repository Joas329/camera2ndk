/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#ifndef CAMERA2_H
#define CAMERA2_H

#include <stdbool.h>
#include <stdint.h>

#include <camera/NdkCameraError.h>
#include <camera/NdkCameraMetadataTags.h>

/**
 * @file camera2.h
 *
 * Camera2 NDK for glibc programs. Every function maps to one function of
 * Android's camera NDK (libcamera2ndk.so), which is loaded through libhybris
 * the first time any function is called.
 *
 * Status codes (camera_status_t) and metadata tags (ACAMERA_*) are
 * Android's. Handles are opaque, the types the application reads are the
 * library's own.
 *
 * Callbacks run on binder threads, not on the thread that registered them.
 */

/************/
/* Metadata */
/************/
typedef enum camera2_type {
    CAMERA2_TYPE_BYTE = 0,
    CAMERA2_TYPE_INT32 = 1,
    CAMERA2_TYPE_FLOAT = 2,
    CAMERA2_TYPE_INT64 = 3,
    CAMERA2_TYPE_DOUBLE = 4,
    CAMERA2_TYPE_RATIONAL = 5,
} camera2_type_t;

typedef struct camera2_rational {
    int32_t numerator;
    int32_t denominator;
} camera2_rational_t;

typedef struct camera2_metadata_entry {
    uint32_t tag;
    camera2_type_t type;
    uint32_t count;
    union {
        const uint8_t *u8;
        const int32_t *i32;
        const float *f;
        const int64_t *i64;
        const double *d;
        const camera2_rational_t *r;
    } data;
} camera2_metadata_entry_t;

struct camera2_metadata;
typedef struct camera2_metadata camera2_metadata_t;

/**
 * Read one entry of camera metadata.
 *
 * @param metadata Metadata to read
 * @param tag ACAMERA_* tag of the entry
 * @param entry Return location for the entry
 * @return ACAMERA_OK, or ACAMERA_ERROR_METADATA_NOT_FOUND if the tag is not set
 */
camera_status_t
camera2_metadata_get_entry(const camera2_metadata_t *metadata,
                           uint32_t tag,
                           camera2_metadata_entry_t *entry);

/**
 * Free camera metadata.
 *
 * @param metadata Metadata to free, may be NULL
 */
void
camera2_metadata_destroy(camera2_metadata_t *metadata);

/***********/
/* Manager */
/***********/
struct camera2_manager;
typedef struct camera2_manager camera2_manager_t;

typedef struct camera2_id_list {
    int count;
    char **ids;
} camera2_id_list_t;

/**
 * Connect to the camera service.
 *
 * @return Manager on success, NULL if the Android libraries cannot be loaded
 */
camera2_manager_t *
camera2_manager_new(void);

/**
 * Disconnect from the camera service.
 *
 * @param manager Manager to free, may be NULL
 */
void
camera2_manager_destroy(camera2_manager_t *manager);

/**
 * List the cameras present.
 *
 * @param manager Camera manager
 * @param ids Return location for the list
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_manager_get_camera_ids(camera2_manager_t *manager,
                               camera2_id_list_t **ids);

/**
 * Free a camera id list.
 *
 * @param ids List to free, may be NULL
 */
void
camera2_id_list_destroy(camera2_id_list_t *ids);

/**
 * Read the static information about a camera.
 *
 * @param manager Camera manager
 * @param camera_id Camera id
 * @param characteristics Return location for the characteristics, to free with camera2_metadata_destroy()
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_manager_get_characteristics(camera2_manager_t *manager,
                                    const char *camera_id,
                                    camera2_metadata_t **characteristics);

/**********/
/* Device */
/**********/
struct camera2_device;
typedef struct camera2_device camera2_device_t;

typedef enum camera2_device_error {
    CAMERA2_DEVICE_ERROR_CAMERA_IN_USE = 1,
    CAMERA2_DEVICE_ERROR_MAX_CAMERAS_IN_USE = 2,
    CAMERA2_DEVICE_ERROR_CAMERA_DISABLED = 3,
    CAMERA2_DEVICE_ERROR_CAMERA_DEVICE = 4,
    CAMERA2_DEVICE_ERROR_CAMERA_SERVICE = 5,
} camera2_device_error_t;

typedef struct camera2_device_listener {
    void *user_data;
    void (*on_disconnected)(camera2_device_t *device, void *user_data);
    void (*on_error)(camera2_device_t *device,
                     camera2_device_error_t error,
                     void *user_data);
} camera2_device_listener_t;

/**
 * Open a camera.
 *
 * @param manager Camera manager
 * @param camera_id Camera id
 * @param listener Listener, copied, or NULL
 * @param device Return location for the device, to close with camera2_device_close()
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_manager_open_camera(camera2_manager_t *manager,
                            const char *camera_id,
                            const camera2_device_listener_t *listener,
                            camera2_device_t **device);

/**
 * Close a camera and free the device.
 *
 * @param device Device to close
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_device_close(camera2_device_t *device);

/**
 * Get the id of an open camera.
 *
 * @param device Camera device
 * @return Camera id, valid until the device is closed, or NULL
 */
const char *
camera2_device_get_id(const camera2_device_t *device);

/***********/
/* Request */
/***********/
struct camera2_request;
typedef struct camera2_request camera2_request_t;

typedef enum camera2_request_template {
    CAMERA2_TEMPLATE_PREVIEW = 1,
    CAMERA2_TEMPLATE_STILL_CAPTURE = 2,
    CAMERA2_TEMPLATE_RECORD = 3,
    CAMERA2_TEMPLATE_VIDEO_SNAPSHOT = 4,
    CAMERA2_TEMPLATE_ZERO_SHUTTER_LAG = 5,
    CAMERA2_TEMPLATE_MANUAL = 6,
} camera2_request_template_t;

/**
 * Create a capture request with the camera's defaults for a use case.
 *
 * @param device Camera device
 * @param template_id Use case
 * @param request Return location for the request, to free with camera2_request_destroy()
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_device_create_capture_request(const camera2_device_t *device,
                                      camera2_request_template_t template_id,
                                      camera2_request_t **request);

/**
 * Create a capture request that can also hold settings for the physical
 * cameras behind a logical camera.
 *
 * @param device Camera device
 * @param template_id Use case
 * @param physical_ids Physical camera ids
 * @param request Return location for the request, to free with camera2_request_destroy()
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_device_create_capture_request_with_physical_ids(const camera2_device_t *device,
                                                        camera2_request_template_t template_id,
                                                        const camera2_id_list_t *physical_ids,
                                                        camera2_request_t **request);

/**
 * Free a capture request.
 *
 * @param request Request to free, may be NULL
 */
void
camera2_request_destroy(camera2_request_t *request);

/**
 * Copy a capture request, with its settings, targets and user context.
 *
 * @param request Request to copy
 * @return The copy, to free with camera2_request_destroy(), or NULL
 */
camera2_request_t *
camera2_request_copy(const camera2_request_t *request);

/**
 * Read one setting of a request.
 *
 * @param request Capture request
 * @param tag ACAMERA_* tag
 * @param entry Return location for the entry
 * @return ACAMERA_OK, or ACAMERA_ERROR_METADATA_NOT_FOUND if the tag is not set
 */
camera_status_t
camera2_request_get_entry(const camera2_request_t *request,
                          uint32_t tag,
                          camera2_metadata_entry_t *entry);

/**
 * List the tags set in a request.
 *
 * @param request Capture request
 * @param count Return location for the number of tags
 * @param tags Return location for the tags, valid until the request changes
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_request_get_all_tags(const camera2_request_t *request,
                             int32_t *count,
                             const uint32_t **tags);

/**
 * Set a setting of a request. One function per value type, count 0 with
 * data NULL removes the setting.
 *
 * @param request Capture request
 * @param tag ACAMERA_* tag
 * @param count Number of values
 * @param data Values, copied
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_request_set_entry_u8(camera2_request_t *request,
                             uint32_t tag,
                             uint32_t count,
                             const uint8_t *data);

/** @copydoc camera2_request_set_entry_u8 */
camera_status_t
camera2_request_set_entry_i32(camera2_request_t *request,
                              uint32_t tag,
                              uint32_t count,
                              const int32_t *data);

/** @copydoc camera2_request_set_entry_u8 */
camera_status_t
camera2_request_set_entry_float(camera2_request_t *request,
                                uint32_t tag,
                                uint32_t count,
                                const float *data);

/** @copydoc camera2_request_set_entry_u8 */
camera_status_t
camera2_request_set_entry_i64(camera2_request_t *request,
                              uint32_t tag,
                              uint32_t count,
                              const int64_t *data);

/** @copydoc camera2_request_set_entry_u8 */
camera_status_t
camera2_request_set_entry_double(camera2_request_t *request,
                                 uint32_t tag,
                                 uint32_t count,
                                 const double *data);

/** @copydoc camera2_request_set_entry_u8 */
camera_status_t
camera2_request_set_entry_rational(camera2_request_t *request,
                                   uint32_t tag,
                                   uint32_t count,
                                   const camera2_rational_t *data);

/**
 * Attach a pointer of the application's to a request. Capture callbacks
 * receive a request carrying the same pointer.
 *
 * @param request Capture request
 * @param context Pointer to attach
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_request_set_user_context(camera2_request_t *request,
                                 void *context);

/**
 * Read the pointer attached with camera2_request_set_user_context().
 *
 * @param request Capture request
 * @param context Return location for the pointer
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_request_get_user_context(const camera2_request_t *request,
                                 void **context);

/**
 * Read one setting for a physical camera of a logical camera.
 *
 * @param request Request from camera2_device_create_capture_request_with_physical_ids()
 * @param physical_id Physical camera id
 * @param tag ACAMERA_* tag
 * @param entry Return location for the entry
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_request_get_entry_physical_camera(const camera2_request_t *request,
                                          const char *physical_id,
                                          uint32_t tag,
                                          camera2_metadata_entry_t *entry);

/**
 * Set a setting for a physical camera of a logical camera. One function per
 * value type.
 *
 * @param request Request from camera2_device_create_capture_request_with_physical_ids()
 * @param physical_id Physical camera id
 * @param tag ACAMERA_* tag
 * @param count Number of values
 * @param data Values, copied
 * @return ACAMERA_OK on success or an ACAMERA_ERROR_* value
 */
camera_status_t
camera2_request_set_entry_physical_camera_u8(camera2_request_t *request,
                                             const char *physical_id,
                                             uint32_t tag,
                                             uint32_t count,
                                             const uint8_t *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera_status_t
camera2_request_set_entry_physical_camera_i32(camera2_request_t *request,
                                              const char *physical_id,
                                              uint32_t tag,
                                              uint32_t count,
                                              const int32_t *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera_status_t
camera2_request_set_entry_physical_camera_float(camera2_request_t *request,
                                                const char *physical_id,
                                                uint32_t tag,
                                                uint32_t count,
                                                const float *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera_status_t
camera2_request_set_entry_physical_camera_i64(camera2_request_t *request,
                                              const char *physical_id,
                                              uint32_t tag,
                                              uint32_t count,
                                              const int64_t *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera_status_t
camera2_request_set_entry_physical_camera_double(camera2_request_t *request,
                                                 const char *physical_id,
                                                 uint32_t tag,
                                                 uint32_t count,
                                                 const double *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera_status_t
camera2_request_set_entry_physical_camera_rational(camera2_request_t *request,
                                                   const char *physical_id,
                                                   uint32_t tag,
                                                   uint32_t count,
                                                   const camera2_rational_t *data);

#endif /* CAMERA2_H */
