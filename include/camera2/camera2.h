/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#ifndef CAMERA2_H
#define CAMERA2_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include <camera2/metadata_tags.h>

/**
 * @file camera2.h
 *
 * Camera2 NDK for glibc programs. Every function maps to one function of
 * Android's camera NDK (libcamera2ndk.so) or media NDK (libmediandk.so),
 * which are loaded through libhybris the first time any function is called.
 *
 * Handles are opaque. Status codes, metadata tags and the other types the
 * application uses are the library's own, so programs need no Android
 * headers.
 *
 * Callbacks run on binder threads, not on the thread that registered them.
 */

/**
 * @defgroup status Status
 *
 * Status codes returned by the library's functions.
 * @{
 */

typedef enum camera2_status {
    CAMERA2_OK = 0,
    CAMERA2_ERROR_UNKNOWN = -1,
    CAMERA2_ERROR_INVALID_PARAMETER = -2,
    CAMERA2_ERROR_NOT_ENOUGH_MEMORY = -3,
    CAMERA2_ERROR_UNSUPPORTED = -4,
    CAMERA2_ERROR_INVALID_OPERATION = -5,
    CAMERA2_ERROR_PERMISSION_DENIED = -6,
    CAMERA2_ERROR_METADATA_NOT_FOUND = -7,
    CAMERA2_ERROR_CAMERA_DISCONNECTED = -8,
    CAMERA2_ERROR_CAMERA_DEVICE = -9,
    CAMERA2_ERROR_CAMERA_SERVICE = -10,
    CAMERA2_ERROR_SESSION_CLOSED = -11,
    CAMERA2_ERROR_STREAM_CONFIGURE_FAIL = -12,
    CAMERA2_ERROR_CAMERA_IN_USE = -13,
    CAMERA2_ERROR_MAX_CAMERAS_IN_USE = -14,
    CAMERA2_ERROR_CAMERA_DISABLED = -15,
    CAMERA2_ERROR_NO_BUFFER_AVAILABLE = -16,
    CAMERA2_ERROR_MAX_IMAGES_ACQUIRED = -17,
    CAMERA2_ERROR_CANNOT_LOCK_IMAGE = -18,
    CAMERA2_ERROR_CANNOT_UNLOCK_IMAGE = -19,
    CAMERA2_ERROR_IMAGE_NOT_LOCKED = -20,
} camera2_status_t;

/**
 * Get the name of a status code, for messages.
 *
 * @param status Status code
 * @return Name of the status, for example "CAMERA2_ERROR_CAMERA_IN_USE"
 */
const char *
camera2_status_to_string(camera2_status_t status);

/** @} */

/**
 * @defgroup metadata Metadata
 *
 * Camera metadata: the characteristics of a camera or the result of a
 * capture, read entry by entry.
 * @{
 */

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
 * @param tag CAMERA2_* tag of the entry
 * @param entry Return location for the entry
 * @return CAMERA2_OK, or CAMERA2_ERROR_METADATA_NOT_FOUND if the tag is not set
 */
camera2_status_t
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

/**
 * List the tags set in camera metadata.
 *
 * @param metadata Metadata to read
 * @param count Return location for the number of tags
 * @param tags Return location for the tags, valid as long as the metadata
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_metadata_get_all_tags(const camera2_metadata_t *metadata,
                              int32_t *count,
                              const uint32_t **tags);

/**
 * Copy camera metadata, for example to keep a capture result after its
 * callback returns.
 *
 * @param metadata Metadata to copy
 * @return The copy, to free with camera2_metadata_destroy(), or NULL
 */
camera2_metadata_t *
camera2_metadata_copy(const camera2_metadata_t *metadata);

/**
 * Check whether a camera's characteristics describe a logical multi-camera
 * and list its physical cameras.
 *
 * @param characteristics Characteristics from camera2_manager_get_characteristics()
 * @param count Return location for the number of physical cameras
 * @param physical_ids Return location for their ids, valid as long as the metadata
 * @return true for a logical multi-camera
 */
bool
camera2_metadata_is_logical_multi_camera(const camera2_metadata_t *characteristics,
                                         size_t *count,
                                         const char *const **physical_ids);

/** @} */

/**
 * @defgroup manager Manager
 *
 * Connection to the camera service: lists the cameras, reads their
 * characteristics and reports when they come and go.
 * @{
 */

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
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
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
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_manager_get_characteristics(camera2_manager_t *manager,
                                    const char *camera_id,
                                    camera2_metadata_t **characteristics);

typedef struct camera2_availability_listener {
    void *user_data;
    void (*on_camera_available)(const char *camera_id, void *user_data);
    void (*on_camera_unavailable)(const char *camera_id, void *user_data);
} camera2_availability_listener_t;

typedef struct camera2_extended_availability_listener {
    void *user_data;
    void (*on_camera_available)(const char *camera_id, void *user_data);
    void (*on_camera_unavailable)(const char *camera_id, void *user_data);
    void (*on_camera_access_priorities_changed)(void *user_data);
    void (*on_physical_camera_available)(const char *camera_id,
                                         const char *physical_camera_id,
                                         void *user_data);
    void (*on_physical_camera_unavailable)(const char *camera_id,
                                           const char *physical_camera_id,
                                           void *user_data);
} camera2_extended_availability_listener_t;

/**
 * Start calling a listener when cameras become available or unavailable.
 * The current state of every camera is reported right away.
 *
 * @param manager Camera manager
 * @param listener Listener, copied
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_manager_register_availability_callback(camera2_manager_t *manager,
                                               const camera2_availability_listener_t *listener);

/**
 * Stop calling a listener registered with
 * camera2_manager_register_availability_callback().
 *
 * @param manager Camera manager
 * @param listener Listener with the same contents as when registered
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_manager_unregister_availability_callback(camera2_manager_t *manager,
                                                 const camera2_availability_listener_t *listener);

/**
 * Start calling an extended availability listener.
 *
 * @param manager Camera manager
 * @param listener Listener, copied
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_manager_register_extended_availability_callback(camera2_manager_t *manager,
                                                        const camera2_extended_availability_listener_t *listener);

/**
 * Stop calling a listener registered with
 * camera2_manager_register_extended_availability_callback().
 *
 * @param manager Camera manager
 * @param listener Listener with the same contents as when registered
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_manager_unregister_extended_availability_callback(camera2_manager_t *manager,
                                                          const camera2_extended_availability_listener_t *listener);

/** @} */

/**
 * @defgroup device Device
 *
 * An open camera.
 * @{
 */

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
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_manager_open_camera(camera2_manager_t *manager,
                            const char *camera_id,
                            const camera2_device_listener_t *listener,
                            camera2_device_t **device);

/**
 * Close a camera and free the device.
 *
 * @param device Device to close
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_device_close(camera2_device_t *device);

/**
 * Get the id of an open camera.
 *
 * @param device Camera device
 * @return Camera id, valid until the device is closed, or NULL
 */
const char *
camera2_device_get_id(const camera2_device_t *device);

/** @} */

/**
 * @defgroup request Request
 *
 * Capture requests: the settings for one capture, created from a template.
 * @{
 */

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
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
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
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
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
 * @param tag CAMERA2_* tag
 * @param entry Return location for the entry
 * @return CAMERA2_OK, or CAMERA2_ERROR_METADATA_NOT_FOUND if the tag is not set
 */
camera2_status_t
camera2_request_get_entry(const camera2_request_t *request,
                          uint32_t tag,
                          camera2_metadata_entry_t *entry);

/**
 * List the tags set in a request.
 *
 * @param request Capture request
 * @param count Return location for the number of tags
 * @param tags Return location for the tags, valid until the request changes
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_get_all_tags(const camera2_request_t *request,
                             int32_t *count,
                             const uint32_t **tags);

/**
 * Set a setting of a request. One function per value type, count 0 with
 * data NULL removes the setting.
 *
 * @param request Capture request
 * @param tag CAMERA2_* tag
 * @param count Number of values
 * @param data Values, copied
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_set_entry_u8(camera2_request_t *request,
                             uint32_t tag,
                             uint32_t count,
                             const uint8_t *data);

/** @copydoc camera2_request_set_entry_u8 */
camera2_status_t
camera2_request_set_entry_i32(camera2_request_t *request,
                              uint32_t tag,
                              uint32_t count,
                              const int32_t *data);

/** @copydoc camera2_request_set_entry_u8 */
camera2_status_t
camera2_request_set_entry_float(camera2_request_t *request,
                                uint32_t tag,
                                uint32_t count,
                                const float *data);

/** @copydoc camera2_request_set_entry_u8 */
camera2_status_t
camera2_request_set_entry_i64(camera2_request_t *request,
                              uint32_t tag,
                              uint32_t count,
                              const int64_t *data);

/** @copydoc camera2_request_set_entry_u8 */
camera2_status_t
camera2_request_set_entry_double(camera2_request_t *request,
                                 uint32_t tag,
                                 uint32_t count,
                                 const double *data);

/** @copydoc camera2_request_set_entry_u8 */
camera2_status_t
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
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_set_user_context(camera2_request_t *request,
                                 void *context);

/**
 * Read the pointer attached with camera2_request_set_user_context().
 *
 * @param request Capture request
 * @param context Return location for the pointer
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_get_user_context(const camera2_request_t *request,
                                 void **context);

/**
 * Read one setting for a physical camera of a logical camera.
 *
 * @param request Request from camera2_device_create_capture_request_with_physical_ids()
 * @param physical_id Physical camera id
 * @param tag CAMERA2_* tag
 * @param entry Return location for the entry
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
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
 * @param tag CAMERA2_* tag
 * @param count Number of values
 * @param data Values, copied
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_set_entry_physical_camera_u8(camera2_request_t *request,
                                             const char *physical_id,
                                             uint32_t tag,
                                             uint32_t count,
                                             const uint8_t *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera2_status_t
camera2_request_set_entry_physical_camera_i32(camera2_request_t *request,
                                              const char *physical_id,
                                              uint32_t tag,
                                              uint32_t count,
                                              const int32_t *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera2_status_t
camera2_request_set_entry_physical_camera_float(camera2_request_t *request,
                                                const char *physical_id,
                                                uint32_t tag,
                                                uint32_t count,
                                                const float *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera2_status_t
camera2_request_set_entry_physical_camera_i64(camera2_request_t *request,
                                              const char *physical_id,
                                              uint32_t tag,
                                              uint32_t count,
                                              const int64_t *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera2_status_t
camera2_request_set_entry_physical_camera_double(camera2_request_t *request,
                                                 const char *physical_id,
                                                 uint32_t tag,
                                                 uint32_t count,
                                                 const double *data);

/** @copydoc camera2_request_set_entry_physical_camera_u8 */
camera2_status_t
camera2_request_set_entry_physical_camera_rational(camera2_request_t *request,
                                                   const char *physical_id,
                                                   uint32_t tag,
                                                   uint32_t count,
                                                   const camera2_rational_t *data);

/** @} */

/**
 * @defgroup image_reader Image reader
 *
 * Image readers: queues of buffers the camera writes frames into.
 * @{
 */

struct camera2_image_reader;
typedef struct camera2_image_reader camera2_image_reader_t;

struct camera2_image;
typedef struct camera2_image camera2_image_t;

struct camera2_window;
typedef struct camera2_window camera2_window_t;

struct camera2_hardware_buffer;
typedef struct camera2_hardware_buffer camera2_hardware_buffer_t;

typedef enum camera2_image_format {
    CAMERA2_IMAGE_FORMAT_RGBA_8888 = 0x1,
    CAMERA2_IMAGE_FORMAT_RGBX_8888 = 0x2,
    CAMERA2_IMAGE_FORMAT_RGB_888 = 0x3,
    CAMERA2_IMAGE_FORMAT_RGB_565 = 0x4,
    CAMERA2_IMAGE_FORMAT_RGBA_FP16 = 0x16,
    CAMERA2_IMAGE_FORMAT_RAW16 = 0x20,
    CAMERA2_IMAGE_FORMAT_PRIVATE = 0x22,
    CAMERA2_IMAGE_FORMAT_YUV_420_888 = 0x23,
    CAMERA2_IMAGE_FORMAT_RAW_PRIVATE = 0x24,
    CAMERA2_IMAGE_FORMAT_RAW10 = 0x25,
    CAMERA2_IMAGE_FORMAT_RAW12 = 0x26,
    CAMERA2_IMAGE_FORMAT_JPEG = 0x100,
    CAMERA2_IMAGE_FORMAT_DEPTH_POINT_CLOUD = 0x101,
    CAMERA2_IMAGE_FORMAT_Y8 = 0x20203859,
    CAMERA2_IMAGE_FORMAT_DEPTH16 = 0x44363159,
    CAMERA2_IMAGE_FORMAT_HEIC = 0x48454946,
    CAMERA2_IMAGE_FORMAT_DEPTH_JPEG = 0x69656963,
} camera2_image_format_t;

typedef enum camera2_hardware_buffer_format {
    CAMERA2_HARDWARE_BUFFER_FORMAT_R8G8B8A8_UNORM = 0x1,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R8G8B8X8_UNORM = 0x2,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R8G8B8_UNORM = 0x3,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R5G6B5_UNORM = 0x4,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R16G16B16A16_FLOAT = 0x16,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R10G10B10A2_UNORM = 0x2b,
    CAMERA2_HARDWARE_BUFFER_FORMAT_BLOB = 0x21,
    CAMERA2_HARDWARE_BUFFER_FORMAT_D16_UNORM = 0x30,
    CAMERA2_HARDWARE_BUFFER_FORMAT_D24_UNORM = 0x31,
    CAMERA2_HARDWARE_BUFFER_FORMAT_D24_UNORM_S8_UINT = 0x32,
    CAMERA2_HARDWARE_BUFFER_FORMAT_D32_FLOAT = 0x33,
    CAMERA2_HARDWARE_BUFFER_FORMAT_D32_FLOAT_S8_UINT = 0x34,
    CAMERA2_HARDWARE_BUFFER_FORMAT_S8_UINT = 0x35,
    CAMERA2_HARDWARE_BUFFER_FORMAT_Y8Cb8Cr8_420 = 0x23,
    CAMERA2_HARDWARE_BUFFER_FORMAT_YCbCr_P010 = 0x36,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R8_UNORM = 0x38,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R16_UINT = 0x39,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R16G16_UINT = 0x3a,
    CAMERA2_HARDWARE_BUFFER_FORMAT_R10G10B10A10_UNORM = 0x3b,
} camera2_hardware_buffer_format_t;

typedef uint64_t camera2_hardware_buffer_usage_t;

#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_NEVER UINT64_C(0)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_RARELY UINT64_C(2)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_OFTEN UINT64_C(3)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_MASK UINT64_C(0xF)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_NEVER (UINT64_C(0) << 4)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_RARELY (UINT64_C(2) << 4)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_OFTEN (UINT64_C(3) << 4)
#define CAMERA2_HARDWARE_BUFFER_USAGE_CPU_WRITE_MASK (UINT64_C(0xF) << 4)
#define CAMERA2_HARDWARE_BUFFER_USAGE_GPU_SAMPLED_IMAGE (UINT64_C(1) << 8)
#define CAMERA2_HARDWARE_BUFFER_USAGE_GPU_FRAMEBUFFER (UINT64_C(1) << 9)
#define CAMERA2_HARDWARE_BUFFER_USAGE_GPU_COLOR_OUTPUT CAMERA2_HARDWARE_BUFFER_USAGE_GPU_FRAMEBUFFER
#define CAMERA2_HARDWARE_BUFFER_USAGE_COMPOSER_OVERLAY (UINT64_C(1) << 11)
#define CAMERA2_HARDWARE_BUFFER_USAGE_PROTECTED_CONTENT (UINT64_C(1) << 14)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VIDEO_ENCODE (UINT64_C(1) << 16)
#define CAMERA2_HARDWARE_BUFFER_USAGE_SENSOR_DIRECT_DATA (UINT64_C(1) << 23)
#define CAMERA2_HARDWARE_BUFFER_USAGE_GPU_DATA_BUFFER (UINT64_C(1) << 24)
#define CAMERA2_HARDWARE_BUFFER_USAGE_GPU_CUBE_MAP (UINT64_C(1) << 25)
#define CAMERA2_HARDWARE_BUFFER_USAGE_GPU_MIPMAP_COMPLETE (UINT64_C(1) << 26)
#define CAMERA2_HARDWARE_BUFFER_USAGE_FRONT_BUFFER (UINT64_C(1) << 32)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_0 (UINT64_C(1) << 28)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_1 (UINT64_C(1) << 29)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_2 (UINT64_C(1) << 30)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_3 (UINT64_C(1) << 31)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_4 (UINT64_C(1) << 48)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_5 (UINT64_C(1) << 49)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_6 (UINT64_C(1) << 50)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_7 (UINT64_C(1) << 51)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_8 (UINT64_C(1) << 52)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_9 (UINT64_C(1) << 53)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_10 (UINT64_C(1) << 54)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_11 (UINT64_C(1) << 55)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_12 (UINT64_C(1) << 56)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_13 (UINT64_C(1) << 57)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_14 (UINT64_C(1) << 58)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_15 (UINT64_C(1) << 59)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_16 (UINT64_C(1) << 60)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_17 (UINT64_C(1) << 61)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_18 (UINT64_C(1) << 62)
#define CAMERA2_HARDWARE_BUFFER_USAGE_VENDOR_19 (UINT64_C(1) << 63)

typedef enum camera2_data_space {
    CAMERA2_DATA_SPACE_UNKNOWN = 0,
    CAMERA2_DATA_SPACE_STANDARD_MASK = 63 << 16,
    CAMERA2_DATA_SPACE_STANDARD_UNSPECIFIED = 0 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT709 = 1 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT601_625 = 2 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT601_625_UNADJUSTED = 3 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT601_525 = 4 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT601_525_UNADJUSTED = 5 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT2020 = 6 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT2020_CONSTANT_LUMINANCE = 7 << 16,
    CAMERA2_DATA_SPACE_STANDARD_BT470M = 8 << 16,
    CAMERA2_DATA_SPACE_STANDARD_FILM = 9 << 16,
    CAMERA2_DATA_SPACE_STANDARD_DCI_P3 = 10 << 16,
    CAMERA2_DATA_SPACE_STANDARD_ADOBE_RGB = 11 << 16,
    CAMERA2_DATA_SPACE_TRANSFER_MASK = 31 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_UNSPECIFIED = 0 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_LINEAR = 1 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_SRGB = 2 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M = 3 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_2 = 4 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_6 = 5 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_8 = 6 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_ST2084 = 7 << 22,
    CAMERA2_DATA_SPACE_TRANSFER_HLG = 8 << 22,
    CAMERA2_DATA_SPACE_RANGE_MASK = 7 << 27,
    CAMERA2_DATA_SPACE_RANGE_UNSPECIFIED = 0 << 27,
    CAMERA2_DATA_SPACE_RANGE_FULL = 1 << 27,
    CAMERA2_DATA_SPACE_RANGE_LIMITED = 2 << 27,
    CAMERA2_DATA_SPACE_RANGE_EXTENDED = 3 << 27,
    CAMERA2_DATA_SPACE_SCRGB_LINEAR = CAMERA2_DATA_SPACE_STANDARD_BT709 |
                                      CAMERA2_DATA_SPACE_TRANSFER_LINEAR |
                                      CAMERA2_DATA_SPACE_RANGE_EXTENDED,
    CAMERA2_DATA_SPACE_SRGB = CAMERA2_DATA_SPACE_STANDARD_BT709 |
                              CAMERA2_DATA_SPACE_TRANSFER_SRGB |
                              CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_SCRGB = CAMERA2_DATA_SPACE_STANDARD_BT709 |
                               CAMERA2_DATA_SPACE_TRANSFER_SRGB |
                               CAMERA2_DATA_SPACE_RANGE_EXTENDED,
    CAMERA2_DATA_SPACE_DISPLAY_P3 = CAMERA2_DATA_SPACE_STANDARD_DCI_P3 |
                                    CAMERA2_DATA_SPACE_TRANSFER_SRGB |
                                    CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_BT2020_PQ = CAMERA2_DATA_SPACE_STANDARD_BT2020 |
                                   CAMERA2_DATA_SPACE_TRANSFER_ST2084 |
                                   CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_BT2020_ITU_PQ = CAMERA2_DATA_SPACE_STANDARD_BT2020 |
                                       CAMERA2_DATA_SPACE_TRANSFER_ST2084 |
                                       CAMERA2_DATA_SPACE_RANGE_LIMITED,
    CAMERA2_DATA_SPACE_ADOBE_RGB = CAMERA2_DATA_SPACE_STANDARD_ADOBE_RGB |
                                   CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_2 |
                                   CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_JFIF = CAMERA2_DATA_SPACE_STANDARD_BT601_625 |
                              CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M |
                              CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_BT601_625 = CAMERA2_DATA_SPACE_STANDARD_BT601_625 |
                                   CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M |
                                   CAMERA2_DATA_SPACE_RANGE_LIMITED,
    CAMERA2_DATA_SPACE_BT601_525 = CAMERA2_DATA_SPACE_STANDARD_BT601_525 |
                                   CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M |
                                   CAMERA2_DATA_SPACE_RANGE_LIMITED,
    CAMERA2_DATA_SPACE_BT2020 = CAMERA2_DATA_SPACE_STANDARD_BT2020 |
                                CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M |
                                CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_BT709 = CAMERA2_DATA_SPACE_STANDARD_BT709 |
                               CAMERA2_DATA_SPACE_TRANSFER_SMPTE_170M |
                               CAMERA2_DATA_SPACE_RANGE_LIMITED,
    CAMERA2_DATA_SPACE_DCI_P3 = CAMERA2_DATA_SPACE_STANDARD_DCI_P3 |
                                CAMERA2_DATA_SPACE_TRANSFER_GAMMA2_6 |
                                CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_SRGB_LINEAR = CAMERA2_DATA_SPACE_STANDARD_BT709 |
                                     CAMERA2_DATA_SPACE_TRANSFER_LINEAR |
                                     CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_BT2020_HLG = CAMERA2_DATA_SPACE_STANDARD_BT2020 |
                                    CAMERA2_DATA_SPACE_TRANSFER_HLG |
                                    CAMERA2_DATA_SPACE_RANGE_FULL,
    CAMERA2_DATA_SPACE_BT2020_ITU_HLG = CAMERA2_DATA_SPACE_STANDARD_BT2020 |
                                        CAMERA2_DATA_SPACE_TRANSFER_HLG |
                                        CAMERA2_DATA_SPACE_RANGE_LIMITED,
    CAMERA2_DATA_SPACE_DEPTH = 4096,
    CAMERA2_DATA_SPACE_DYNAMIC_DEPTH = 4098,
} camera2_data_space_t;

typedef struct camera2_rect {
    int32_t left;
    int32_t top;
    int32_t right;
    int32_t bottom;
} camera2_rect_t;

typedef struct camera2_image_listener {
    void *user_data;
    void (*on_image_available)(camera2_image_reader_t *reader, void *user_data);
} camera2_image_listener_t;

typedef struct camera2_buffer_removed_listener {
    void *user_data;
    void (*on_buffer_removed)(camera2_image_reader_t *reader,
                              camera2_hardware_buffer_t *buffer,
                              void *user_data);
} camera2_buffer_removed_listener_t;

/**
 * Create an image reader, a queue of max_images buffers the camera writes
 * frames into.
 *
 * @param width Width in pixels
 * @param height Height in pixels
 * @param format A camera2_image_format_t value
 * @param max_images Most images the application holds at once
 * @param reader Return location for the reader, to free with
 *        camera2_image_reader_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_new(int32_t width,
                         int32_t height,
                         int32_t format,
                         int32_t max_images,
                         camera2_image_reader_t **reader);

/**
 * Create an image reader with explicit buffer usage flags.
 *
 * @param width Width in pixels
 * @param height Height in pixels
 * @param format A camera2_image_format_t value
 * @param usage CAMERA2_HARDWARE_BUFFER_USAGE_* flags
 * @param max_images Most images the application holds at once
 * @param reader Return location for the reader
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_new_with_usage(int32_t width,
                                    int32_t height,
                                    int32_t format,
                                    uint64_t usage,
                                    int32_t max_images,
                                    camera2_image_reader_t **reader);

/**
 * Create an image reader from a hardware buffer format and data space.
 *
 * @param width Width in pixels
 * @param height Height in pixels
 * @param usage CAMERA2_HARDWARE_BUFFER_USAGE_* flags
 * @param max_images Most images the application holds at once
 * @param hardware_buffer_format A camera2_hardware_buffer_format_t value
 * @param data_space A camera2_data_space_t value
 * @param reader Return location for the reader
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_new_with_data_space(int32_t width,
                                         int32_t height,
                                         uint64_t usage,
                                         int32_t max_images,
                                         uint32_t hardware_buffer_format,
                                         int32_t data_space,
                                         camera2_image_reader_t **reader);

/**
 * Free an image reader. Its images must be destroyed first.
 *
 * @param reader Reader to free, may be NULL
 */
void
camera2_image_reader_destroy(camera2_image_reader_t *reader);

/**
 * Get the window the camera draws into.
 *
 * @param reader Image reader
 * @param window Return location for the window, owned by the reader
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_get_window(camera2_image_reader_t *reader,
                                camera2_window_t **window);

/**
 * Get the width a reader was created with.
 *
 * @param reader Image reader
 * @param width Return location for the width
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_get_width(const camera2_image_reader_t *reader,
                               int32_t *width);

/**
 * Get the height a reader was created with.
 *
 * @param reader Image reader
 * @param height Return location for the height
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_get_height(const camera2_image_reader_t *reader,
                                int32_t *height);

/**
 * Get the format a reader was created with.
 *
 * @param reader Image reader
 * @param format Return location for the format
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_get_format(const camera2_image_reader_t *reader,
                                int32_t *format);

/**
 * Get the most images the application can hold at once.
 *
 * @param reader Image reader
 * @param max_images Return location for the count
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_get_max_images(const camera2_image_reader_t *reader,
                                    int32_t *max_images);

/**
 * Take the oldest image from the queue.
 *
 * @param reader Image reader
 * @param image Return location for the image, to free with
 *        camera2_image_destroy()
 * @return CAMERA2_OK, CAMERA2_ERROR_NO_BUFFER_AVAILABLE if the queue is
 *         empty, or CAMERA2_ERROR_MAX_IMAGES_ACQUIRED
 */
camera2_status_t
camera2_image_reader_acquire_next_image(camera2_image_reader_t *reader,
                                        camera2_image_t **image);

/**
 * Take the newest image from the queue and drop the older ones.
 *
 * @param reader Image reader
 * @param image Return location for the image, to free with
 *        camera2_image_destroy()
 * @return CAMERA2_OK, CAMERA2_ERROR_NO_BUFFER_AVAILABLE if the queue is
 *         empty, or CAMERA2_ERROR_MAX_IMAGES_ACQUIRED
 */
camera2_status_t
camera2_image_reader_acquire_latest_image(camera2_image_reader_t *reader,
                                          camera2_image_t **image);

/**
 * Take the oldest image without waiting for the camera to finish writing it.
 *
 * @param reader Image reader
 * @param image Return location for the image
 * @param acquire_fence_fd Return location for a fence to wait on before
 *        reading, or -1
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_acquire_next_image_async(camera2_image_reader_t *reader,
                                              camera2_image_t **image,
                                              int *acquire_fence_fd);

/**
 * Take the newest image without waiting for the camera to finish writing it.
 *
 * @param reader Image reader
 * @param image Return location for the image
 * @param acquire_fence_fd Return location for a fence to wait on before
 *        reading, or -1
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_acquire_latest_image_async(camera2_image_reader_t *reader,
                                                camera2_image_t **image,
                                                int *acquire_fence_fd);

/**
 * Set the listener called when new images arrive.
 *
 * @param reader Image reader
 * @param listener Listener, copied, or NULL to remove it
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_set_image_listener(camera2_image_reader_t *reader,
                                        const camera2_image_listener_t *listener);

/**
 * Set the listener called when the reader drops a buffer.
 *
 * @param reader Image reader
 * @param listener Listener, copied, or NULL to remove it
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_reader_set_buffer_removed_listener(camera2_image_reader_t *reader,
                                                 const camera2_buffer_removed_listener_t *listener);

/** @} */

/**
 * @defgroup image Image
 *
 * Images: frames taken from an image reader.
 * @{
 */

/**
 * Give an image back to its reader. Can be called from any thread.
 *
 * @param image Image to free, may be NULL
 */
void
camera2_image_destroy(camera2_image_t *image);

/**
 * Give an image back to its reader once a fence signals.
 *
 * @param image Image to free
 * @param release_fence_fd Fence the reader waits on, or -1, ownership passes
 *        to the reader
 */
void
camera2_image_destroy_async(camera2_image_t *image,
                            int release_fence_fd);

/**
 * Get the width of an image.
 *
 * @param image Image
 * @param width Return location for the width
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_width(const camera2_image_t *image,
                        int32_t *width);

/**
 * Get the height of an image.
 *
 * @param image Image
 * @param height Return location for the height
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_height(const camera2_image_t *image,
                         int32_t *height);

/**
 * Get the format of an image.
 *
 * @param image Image
 * @param format Return location for the format
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_format(const camera2_image_t *image,
                         int32_t *format);

/**
 * Get the part of an image that holds valid pixels.
 *
 * @param image Image
 * @param rect Return location for the rectangle
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_crop_rect(const camera2_image_t *image,
                            camera2_rect_t *rect);

/**
 * Get the time the image's exposure started.
 *
 * @param image Image
 * @param timestamp_ns Return location for the time in nanoseconds, matches
 *        CAMERA2_SENSOR_TIMESTAMP in the capture result
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_timestamp(const camera2_image_t *image,
                            int64_t *timestamp_ns);

/**
 * Get the number of planes, for example 3 for YUV_420_888.
 *
 * @param image Image
 * @param count Return location for the number of planes
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_number_of_planes(const camera2_image_t *image,
                                   int32_t *count);

/**
 * Get the distance in bytes between two pixels of a row of a plane.
 *
 * @param image Image
 * @param plane Plane index
 * @param pixel_stride Return location for the stride
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_plane_pixel_stride(const camera2_image_t *image,
                                     int plane,
                                     int32_t *pixel_stride);

/**
 * Get the distance in bytes between the starts of two rows of a plane.
 *
 * @param image Image
 * @param plane Plane index
 * @param row_stride Return location for the stride
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_plane_row_stride(const camera2_image_t *image,
                                   int plane,
                                   int32_t *row_stride);

/**
 * Get the pixels of a plane.
 *
 * @param image Image
 * @param plane Plane index
 * @param data Return location for the pixels, valid until the image is destroyed
 * @param length Return location for the length in bytes
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_plane_data(const camera2_image_t *image,
                             int plane,
                             uint8_t **data,
                             int *length);

/**
 * Get the graphics buffer behind an image.
 *
 * @param image Image
 * @param buffer Return location for the buffer, valid until the image is destroyed
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_hardware_buffer(const camera2_image_t *image,
                                  camera2_hardware_buffer_t **buffer);

/**
 * Get the data space (colour space) of an image.
 *
 * @param image Image
 * @param data_space Return location for a camera2_data_space_t value
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_data_space(const camera2_image_t *image,
                             int32_t *data_space);

/** @} */

/**
 * @defgroup dmabuf Dmabuf
 *
 * Dmabuf: an image's buffer described the way Linux describes graphics
 * buffers, so GTK, GStreamer or Vulkan can use it without copying.
 * @{
 */

#define CAMERA2_DMABUF_MAX_PLANES 4

typedef struct camera2_dmabuf_plane {
    uint32_t offset;
    uint32_t stride;
} camera2_dmabuf_plane_t;

/**
 * An image's buffer described as a Linux dmabuf.
 */
typedef struct camera2_dmabuf {
    int fd;
    uint32_t width;
    uint32_t height;
    uint32_t fourcc;
    uint64_t modifier;
    uint32_t n_planes;
    camera2_dmabuf_plane_t planes[CAMERA2_DMABUF_MAX_PLANES];
} camera2_dmabuf_t;

/**
 * Describe the buffer behind an image as a dmabuf, so other Linux libraries
 * can use it without copying. Only YUV_420_888 images are supported.
 *
 * The reader's usage must include CAMERA2_HARDWARE_BUFFER_USAGE_CPU_READ_RARELY:
 * the plane offsets are learned by locking a buffer for the CPU, once per kind
 * of buffer, and a buffer can only be locked if it was allocated for the CPU.
 * The pixels are never read.
 *
 * @param image Image
 * @param dmabuf Return location for the description. Its fd stays valid
 *        until the image is destroyed, dup() it to keep it longer
 * @return CAMERA2_OK, CAMERA2_ERROR_UNSUPPORTED if the image is not
 *         YUV_420_888 or its buffer is not a dmabuf,
 *         CAMERA2_ERROR_CANNOT_LOCK_IMAGE if the reader's usage lacks CPU
 *         reads, or another CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_image_get_dmabuf(const camera2_image_t *image,
                         camera2_dmabuf_t *dmabuf);

/** @} */

/**
 * @defgroup output Outputs
 *
 * Outputs: the windows a session draws into and a request sends its frames to.
 * @{
 */

struct camera2_output_target;
typedef struct camera2_output_target camera2_output_target_t;

struct camera2_session_output;
typedef struct camera2_session_output camera2_session_output_t;

struct camera2_session_output_container;
typedef struct camera2_session_output_container camera2_session_output_container_t;

/**
 * Create an output target: a window a capture request sends frames to.
 *
 * @param window Window from camera2_image_reader_get_window()
 * @param target Return location for the target, to free with
 *        camera2_output_target_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_output_target_new(camera2_window_t *window,
                          camera2_output_target_t **target);

/**
 * Free an output target.
 *
 * @param target Target to free, may be NULL
 */
void
camera2_output_target_destroy(camera2_output_target_t *target);

/**
 * Make a request send frames to a target. The target's window must be an
 * output of the session the request is submitted to.
 *
 * @param request Capture request
 * @param target Output target
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_add_target(camera2_request_t *request,
                           const camera2_output_target_t *target);

/**
 * Stop a request from sending frames to a target.
 *
 * @param request Capture request
 * @param target Output target
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_request_remove_target(camera2_request_t *request,
                              const camera2_output_target_t *target);

/**
 * Create a session output: a window a capture session is set up to draw into.
 *
 * @param window Window from camera2_image_reader_get_window()
 * @param output Return location for the output, to free with
 *        camera2_session_output_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_output_new(camera2_window_t *window,
                           camera2_session_output_t **output);

/**
 * Create a session output whose stream can be shared by several windows.
 *
 * @param window First window
 * @param output Return location for the output
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_shared_output_new(camera2_window_t *window,
                                  camera2_session_output_t **output);

/**
 * Add a window to a shared session output.
 *
 * @param output Output from camera2_session_shared_output_new()
 * @param window Window to add
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_shared_output_add(camera2_session_output_t *output,
                                  camera2_window_t *window);

/**
 * Remove a window from a shared session output.
 *
 * @param output Output from camera2_session_shared_output_new()
 * @param window Window to remove
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_shared_output_remove(camera2_session_output_t *output,
                                     camera2_window_t *window);

/**
 * Create a session output fed by one physical camera of a logical camera.
 *
 * @param window Window to draw into
 * @param physical_id Physical camera id
 * @param output Return location for the output
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_physical_output_new(camera2_window_t *window,
                                    const char *physical_id,
                                    camera2_session_output_t **output);

/**
 * Free a session output.
 *
 * @param output Output to free, may be NULL
 */
void
camera2_session_output_destroy(camera2_session_output_t *output);

/**
 * Create an empty set of session outputs.
 *
 * @param container Return location for the set, to free with
 *        camera2_session_output_container_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_output_container_new(camera2_session_output_container_t **container);

/**
 * Free a set of session outputs. The outputs themselves are not freed.
 *
 * @param container Set to free, may be NULL
 */
void
camera2_session_output_container_destroy(camera2_session_output_container_t *container);

/**
 * Add an output to a set.
 *
 * @param container Output set
 * @param output Output to add
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_output_container_add(camera2_session_output_container_t *container,
                                     const camera2_session_output_t *output);

/**
 * Remove an output from a set.
 *
 * @param container Output set
 * @param output Output to remove
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_output_container_remove(camera2_session_output_container_t *container,
                                        const camera2_session_output_t *output);

/** @} */

/**
 * @defgroup session Session
 *
 * Capture sessions: send capture requests to a set of outputs and report the results.
 * @{
 */

struct camera2_session;
typedef struct camera2_session camera2_session_t;

typedef struct camera2_session_listener {
    void *user_data;
    void (*on_closed)(camera2_session_t *session, void *user_data);
    void (*on_ready)(camera2_session_t *session, void *user_data);
    void (*on_active)(camera2_session_t *session, void *user_data);
} camera2_session_listener_t;

typedef enum camera2_capture_failure_reason {
    CAMERA2_CAPTURE_FAILURE_REASON_FLUSHED = 0,
    CAMERA2_CAPTURE_FAILURE_REASON_ERROR = 1,
} camera2_capture_failure_reason_t;

/** Sequence id when a capture could not be submitted. */
#define CAMERA2_CAPTURE_SEQUENCE_ID_NONE (-1)

typedef struct camera2_capture_failure {
    int64_t frame_number;
    camera2_capture_failure_reason_t reason;
    int sequence_id;
    bool was_image_captured;
    const char *physical_camera_id; /* failing physical camera, or NULL */
} camera2_capture_failure_t;

typedef struct camera2_capture_listener {
    void *user_data;
    void (*on_started)(camera2_session_t *session,
                       const camera2_request_t *request,
                       int64_t timestamp,
                       int64_t frame_number,
                       void *user_data);
    void (*on_progressed)(camera2_session_t *session,
                          camera2_request_t *request,
                          const camera2_metadata_t *result,
                          void *user_data);
    void (*on_completed)(camera2_session_t *session,
                         camera2_request_t *request,
                         const camera2_metadata_t *result,
                         void *user_data);
    void (*on_logical_completed)(camera2_session_t *session,
                                 camera2_request_t *request,
                                 const camera2_metadata_t *result,
                                 size_t physical_count,
                                 const char **physical_ids,
                                 const camera2_metadata_t **physical_results,
                                 void *user_data);
    void (*on_failed)(camera2_session_t *session,
                      camera2_request_t *request,
                      const camera2_capture_failure_t *failure,
                      void *user_data);
    void (*on_sequence_completed)(camera2_session_t *session,
                                  int sequence_id,
                                  int64_t frame_number,
                                  void *user_data);
    void (*on_sequence_aborted)(camera2_session_t *session,
                                int sequence_id,
                                void *user_data);
    void (*on_buffer_lost)(camera2_session_t *session,
                           camera2_request_t *request,
                           camera2_window_t *window,
                           int64_t frame_number,
                           void *user_data);
} camera2_capture_listener_t;

typedef void (*camera2_window_prepared_callback_t)(camera2_session_t *session,
                                                   camera2_window_t *window,
                                                   void *user_data);

/**
 * Create a capture session drawing into a set of outputs. A device has one
 * session at a time: creating one closes the previous one.
 *
 * @param device Camera device
 * @param outputs Outputs of the session
 * @param listener Listener, copied, or NULL
 * @param session Return location for the session, it is freed after
 *        on_closed, once camera2_session_close() was called or the device
 *        closed
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_device_create_capture_session(camera2_device_t *device,
                                      const camera2_session_output_container_t *outputs,
                                      const camera2_session_listener_t *listener,
                                      camera2_session_t **session);

/**
 * Create a capture session with settings that are expensive to change
 * later, from the camera's CAMERA2_REQUEST_AVAILABLE_SESSION_KEYS.
 *
 * @param device Camera device
 * @param outputs Outputs of the session
 * @param parameters Request holding the session settings
 * @param listener Listener, copied, or NULL
 * @param session Return location for the session
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_device_create_capture_session_with_session_parameters(camera2_device_t *device,
                                                              const camera2_session_output_container_t *outputs,
                                                              const camera2_request_t *parameters,
                                                              const camera2_session_listener_t *listener,
                                                              camera2_session_t **session);

/**
 * Check whether a camera supports a set of outputs, without creating a
 * session.
 *
 * @param device Camera device
 * @param outputs Outputs to check
 * @return CAMERA2_OK if supported, CAMERA2_ERROR_STREAM_CONFIGURE_FAIL if
 *         not, or CAMERA2_ERROR_UNSUPPORTED if the camera cannot tell
 */
camera2_status_t
camera2_device_is_session_configuration_supported(const camera2_device_t *device,
                                                  const camera2_session_output_container_t *outputs);

/**
 * Close a session. Repeating requests stop, submitted captures finish, then
 * on_closed is called and the session is freed.
 *
 * @param session Session to close
 */
void
camera2_session_close(camera2_session_t *session);

/**
 * Get the device a session belongs to.
 *
 * @param session Capture session
 * @param device Return location for the device
 * @return CAMERA2_OK on success or CAMERA2_ERROR_SESSION_CLOSED
 */
camera2_status_t
camera2_session_get_device(camera2_session_t *session,
                           camera2_device_t **device);

/**
 * Submit requests to be captured once each, in order.
 *
 * Progress is reported through the listener: on_started, on_completed or
 * on_failed for each capture, then on_sequence_completed or
 * on_sequence_aborted once for the whole sequence. The request and result
 * passed to these callbacks are valid only while the callback runs, copy the
 * result with camera2_metadata_copy() to keep it. on_started gets -1 as frame
 * number, the _v2 variants give the real one.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_capture(camera2_session_t *session,
                        const camera2_capture_listener_t *listener,
                        int count,
                        camera2_request_t **requests,
                        int *sequence_id);

/**
 * Capture requests over and over, replacing any previous repeating request.
 * Progress is reported as for camera2_session_capture().
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_set_repeating_request(camera2_session_t *session,
                                      const camera2_capture_listener_t *listener,
                                      int count,
                                      camera2_request_t **requests,
                                      int *sequence_id);

/**
 * Stop the repeating request.
 *
 * @param session Capture session
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_stop_repeating(camera2_session_t *session);

/**
 * Drop all pending and repeating captures as fast as possible.
 *
 * @param session Capture session
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_abort_captures(camera2_session_t *session);

/**
 * Apply changes made to a shared output to a running session.
 *
 * @param session Capture session
 * @param output Shared output of the session
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_update_shared_output(camera2_session_t *session,
                                     camera2_session_output_t *output);

/**
 * Like camera2_session_capture(), with results of the physical cameras of a
 * logical camera through on_logical_completed.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_logical_camera_capture(camera2_session_t *session,
                                       const camera2_capture_listener_t *listener,
                                       int count,
                                       camera2_request_t **requests,
                                       int *sequence_id);

/**
 * Like camera2_session_set_repeating_request(), with results of the
 * physical cameras of a logical camera through on_logical_completed.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_logical_camera_set_repeating_request(camera2_session_t *session,
                                                     const camera2_capture_listener_t *listener,
                                                     int count,
                                                     camera2_request_t **requests,
                                                     int *sequence_id);

/**
 * Like camera2_session_capture(), with the frame number in on_started.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_capture_v2(camera2_session_t *session,
                           const camera2_capture_listener_t *listener,
                           int count,
                           camera2_request_t **requests,
                           int *sequence_id);

/**
 * Like camera2_session_set_repeating_request(), with the frame number in
 * on_started.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_set_repeating_request_v2(camera2_session_t *session,
                                         const camera2_capture_listener_t *listener,
                                         int count,
                                         camera2_request_t **requests,
                                         int *sequence_id);

/**
 * Like camera2_session_logical_camera_capture(), with the frame number in
 * on_started.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_logical_camera_capture_v2(camera2_session_t *session,
                                          const camera2_capture_listener_t *listener,
                                          int count,
                                          camera2_request_t **requests,
                                          int *sequence_id);

/**
 * Like camera2_session_logical_camera_set_repeating_request(), with the
 * frame number in on_started.
 *
 * @param session Capture session
 * @param listener Listener for these captures, copied, or NULL
 * @param count Number of requests
 * @param requests Requests, read during the call
 * @param sequence_id Return location for the sequence id, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_logical_camera_set_repeating_request_v2(camera2_session_t *session,
                                                        const camera2_capture_listener_t *listener,
                                                        int count,
                                                        camera2_request_t **requests,
                                                        int *sequence_id);

/**
 * Set the function called when camera2_session_prepare_window() finishes.
 *
 * @param session Capture session
 * @param user_data Passed to the callback
 * @param callback Callback, or NULL
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_set_window_prepared_callback(camera2_session_t *session,
                                             void *user_data,
                                             camera2_window_prepared_callback_t callback);

/**
 * Allocate the buffers of an output ahead of its first capture, to avoid a
 * delay then.
 *
 * @param session Capture session
 * @param window Window of one of the session's outputs
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_session_prepare_window(camera2_session_t *session,
                               camera2_window_t *window);

/** @} */

/**
 * @defgroup media_format Media format
 *
 * Settings of an encoder or of a muxer track, as key and value pairs.
 * @{
 */

struct camera2_media_format;
/** Codec or track settings, as key and value pairs. */
typedef struct camera2_media_format camera2_media_format_t;

typedef enum camera2_format_key {
    CAMERA2_FORMAT_KEY_MIME,
    CAMERA2_FORMAT_KEY_WIDTH,
    CAMERA2_FORMAT_KEY_HEIGHT,
    CAMERA2_FORMAT_KEY_BIT_RATE,
    CAMERA2_FORMAT_KEY_FRAME_RATE,
    CAMERA2_FORMAT_KEY_I_FRAME_INTERVAL,
    CAMERA2_FORMAT_KEY_COLOR_FORMAT,
    CAMERA2_FORMAT_KEY_SAMPLE_RATE,
    CAMERA2_FORMAT_KEY_CHANNEL_COUNT,
    CAMERA2_FORMAT_KEY_AAC_PROFILE,
    CAMERA2_FORMAT_KEY_MAX_INPUT_SIZE,
} camera2_format_key_t;

/**
 * Create an empty media format.
 *
 * @param format Return location for the format, to free with
 *        camera2_media_format_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_media_format_new(camera2_media_format_t **format);

/**
 * Free a media format.
 *
 * @param format Format to free, may be NULL
 */
void
camera2_media_format_destroy(camera2_media_format_t *format);

/**
 * Set an integer value. Does nothing if the device has no such key.
 *
 * @param format Media format
 * @param key Key
 * @param value Value
 */
void
camera2_media_format_set_int32(camera2_media_format_t *format,
                               camera2_format_key_t key,
                               int32_t value);

/**
 * Set a string value. Does nothing if the device has no such key.
 *
 * @param format Media format
 * @param key Key
 * @param value Value, copied
 */
void
camera2_media_format_set_string(camera2_media_format_t *format,
                                camera2_format_key_t key,
                                const char *value);

/**
 * Get an integer value.
 *
 * @param format Media format
 * @param key Key
 * @param value Return location for the value
 * @return true if the format has the key
 */
bool
camera2_media_format_get_int32(const camera2_media_format_t *format,
                               camera2_format_key_t key,
                               int32_t *value);

/**
 * Describe a format, for messages.
 *
 * @param format Media format
 * @return Every key and value, owned by the format and valid until it
 *         changes or is freed
 */
const char *
camera2_media_format_to_string(const camera2_media_format_t *format);

/** @} */

/**
 * @defgroup codec Encoder
 *
 * Android's encoders (MediaCodec). A video encoder makes an input surface,
 * a camera2_window_t that is added to a capture session as an output: the
 * camera then draws straight into the encoder. An audio encoder is fed by
 * hand, one input buffer after another. The encoded data is taken from
 * either the same way.
 * @{
 */

struct camera2_codec;
/** A hardware encoder. */
typedef struct camera2_codec camera2_codec_t;

/* MIME types of encoders, as Android's MediaFormat.MIMETYPE_*. The NDK has no symbols for them. */
#define CAMERA2_MIME_VIDEO_AVC "video/avc"
#define CAMERA2_MIME_VIDEO_HEVC "video/hevc"
#define CAMERA2_MIME_AUDIO_AAC "audio/mp4a-latm"
#define CAMERA2_AAC_PROFILE_LC 2

/** Color format of an encoder fed from an input surface, Android's
 *  MediaCodecInfo.CodecCapabilities.COLOR_FormatSurface. The NDK has no
 *  symbol for it. */
#define CAMERA2_CODEC_COLOR_FORMAT_SURFACE 0x7f000789

/** Flags for camera2_codec_configure(). */
typedef enum camera2_codec_configure_flag {
    CAMERA2_CODEC_CONFIGURE_FLAG_ENCODE = 1,
} camera2_codec_configure_flag_t;

/** Flags of an encoded buffer. */
typedef enum camera2_codec_buffer_flag {
    CAMERA2_CODEC_BUFFER_FLAG_KEY_FRAME = 1,
    CAMERA2_CODEC_BUFFER_FLAG_CODEC_CONFIG = 2,
    CAMERA2_CODEC_BUFFER_FLAG_END_OF_STREAM = 4,
    CAMERA2_CODEC_BUFFER_FLAG_PARTIAL_FRAME = 8,
} camera2_codec_buffer_flag_t;

/** What camera2_codec_dequeue_output_buffer() returns when there is no buffer. */
typedef enum camera2_codec_info {
    CAMERA2_CODEC_INFO_TRY_AGAIN_LATER = -1,
    CAMERA2_CODEC_INFO_OUTPUT_FORMAT_CHANGED = -2,
    CAMERA2_CODEC_INFO_OUTPUT_BUFFERS_CHANGED = -3,
} camera2_codec_info_t;

/** Where an encoded buffer's data is and what it holds. */
typedef struct camera2_codec_buffer_info {
    int32_t offset; /**< Start of the data in the buffer */
    int32_t size; /**< Bytes of data */
    int64_t presentation_time_us; /**< Timestamp, in microseconds */
    uint32_t flags; /**< CAMERA2_CODEC_BUFFER_FLAG_* flags */
} camera2_codec_buffer_info_t;

/**
 * Create the device's encoder for a type of video or audio.
 *
 * @param mime A CAMERA2_MIME_* type
 * @param codec Return location for the encoder, to free with
 *        camera2_codec_destroy()
 * @return CAMERA2_OK on success, CAMERA2_ERROR_UNSUPPORTED if the device has
 *         no such encoder
 */
camera2_status_t
camera2_codec_new_encoder(const char *mime,
                          camera2_codec_t **codec);

/**
 * Free an encoder, stopping it first if needed.
 *
 * @param codec Encoder to free, may be NULL
 */
void
camera2_codec_destroy(camera2_codec_t *codec);

/**
 * Set an encoder up. For an encoder fed from an input surface, the format
 * has CAMERA2_FORMAT_KEY_COLOR_FORMAT set to
 * CAMERA2_CODEC_COLOR_FORMAT_SURFACE.
 *
 * @param codec Encoder
 * @param format Size, bit rate, frame rate and the other settings
 * @param surface Output surface for a decoder, NULL for an encoder
 * @param flags CAMERA2_CODEC_CONFIGURE_FLAG_* flags
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_configure(camera2_codec_t *codec,
                        const camera2_media_format_t *format,
                        camera2_window_t *surface,
                        uint32_t flags);

/**
 * Create the surface an encoder takes its frames from. Call after
 * camera2_codec_configure() and before camera2_codec_start().
 *
 * @param codec Encoder
 * @param surface Return location for the surface, to free with
 *        camera2_window_release() once the encoder is freed
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_create_input_surface(camera2_codec_t *codec,
                                   camera2_window_t **surface);

/**
 * Create an input surface that outlives encoders: one encoder after
 * another can take it with camera2_codec_set_input_surface(), so a capture
 * session can keep it as its output across recordings.
 *
 * @param surface Return location for the surface, to free with
 *        camera2_window_release()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_create_persistent_input_surface(camera2_window_t **surface);

/**
 * Feed an encoder from a persistent input surface. Call after
 * camera2_codec_configure() and before camera2_codec_start().
 *
 * @param codec Encoder
 * @param surface Surface from camera2_codec_create_persistent_input_surface()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_set_input_surface(camera2_codec_t *codec,
                                camera2_window_t *surface);

/**
 * Start an encoder.
 *
 * @param codec Encoder
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_start(camera2_codec_t *codec);

/**
 * Stop an encoder. It can be configured and started again.
 *
 * @param codec Encoder
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_stop(camera2_codec_t *codec);

/**
 * Tell an encoder fed from a surface that no more frames will come. The
 * last encoded buffer then has CAMERA2_CODEC_BUFFER_FLAG_END_OF_STREAM.
 *
 * @param codec Encoder
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_signal_end_of_input_stream(camera2_codec_t *codec);

/**
 * Wait for an empty input buffer, for an encoder fed by hand.
 *
 * @param codec Encoder
 * @param timeout_us Longest wait in microseconds, 0 not to wait, -1 to wait
 *        for ever
 * @return Index of the buffer, to pass to camera2_codec_get_input_buffer()
 *         and camera2_codec_queue_input_buffer(); or
 *         CAMERA2_CODEC_INFO_TRY_AGAIN_LATER; or another negative number on
 *         error
 */
ssize_t
camera2_codec_dequeue_input_buffer(camera2_codec_t *codec,
                                   int64_t timeout_us);

/**
 * Get an input buffer's memory, to copy the data to encode into.
 *
 * @param codec Encoder
 * @param index Index from camera2_codec_dequeue_input_buffer()
 * @param size Return location for the buffer's size, or NULL
 * @return The buffer, valid until it is queued. NULL on error
 */
uint8_t *
camera2_codec_get_input_buffer(camera2_codec_t *codec,
                               size_t index,
                               size_t *size);

/**
 * Give a filled input buffer to the encoder. Queue one with
 * CAMERA2_CODEC_BUFFER_FLAG_END_OF_STREAM, empty or not, after the last data.
 *
 * @param codec Encoder
 * @param index Index from camera2_codec_dequeue_input_buffer()
 * @param offset Start of the data in the buffer
 * @param size Bytes of data
 * @param presentation_time_us Timestamp of the data, in microseconds
 * @param flags CAMERA2_CODEC_BUFFER_FLAG_* flags
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_queue_input_buffer(camera2_codec_t *codec,
                                 size_t index,
                                 size_t offset,
                                 size_t size,
                                 int64_t presentation_time_us,
                                 uint32_t flags);

/**
 * Wait for the next encoded buffer.
 *
 * @param codec Encoder
 * @param info Return location for where the data is and what it holds
 * @param timeout_us Longest wait in microseconds, 0 not to wait, -1 to wait
 *        for ever
 * @return Index of the buffer, to pass to camera2_codec_get_output_buffer()
 *         and camera2_codec_release_output_buffer(); or a
 *         CAMERA2_CODEC_INFO_* value; or another negative number on error
 */
ssize_t
camera2_codec_dequeue_output_buffer(camera2_codec_t *codec,
                                    camera2_codec_buffer_info_t *info,
                                    int64_t timeout_us);

/**
 * Get an encoded buffer's memory.
 *
 * @param codec Encoder
 * @param index Index from camera2_codec_dequeue_output_buffer()
 * @param size Return location for the buffer's size, or NULL
 * @return The buffer, valid until it is released; its data is at the
 *         offset in the buffer's info. NULL on error
 */
uint8_t *
camera2_codec_get_output_buffer(camera2_codec_t *codec,
                                size_t index,
                                size_t *size);

/**
 * Give an encoded buffer back to the encoder.
 *
 * @param codec Encoder
 * @param index Index from camera2_codec_dequeue_output_buffer()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_release_output_buffer(camera2_codec_t *codec,
                                    size_t index);

/**
 * Get what an encoder produces, with its codec configuration. Ready when
 * camera2_codec_dequeue_output_buffer() returns
 * CAMERA2_CODEC_INFO_OUTPUT_FORMAT_CHANGED; it is what a muxer track is
 * added with.
 *
 * @param codec Encoder
 * @param format Return location for the format, to free with
 *        camera2_media_format_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_codec_get_output_format(camera2_codec_t *codec,
                                camera2_media_format_t **format);

/**
 * Drop a reference to a window, such as an encoder's input surface.
 *
 * @param window Window, may be NULL
 */
void
camera2_window_release(camera2_window_t *window);

/** @} */

/**
 * @defgroup muxer Muxer
 *
 * Android's container writer (MediaMuxer): puts encoded frames into a video
 * file, such as an MP4.
 * @{
 */

struct camera2_muxer;
/** Writes encoded tracks into a container file. */
typedef struct camera2_muxer camera2_muxer_t;

/** Container formats a muxer writes. */
typedef enum camera2_muxer_output_format {
    CAMERA2_MUXER_OUTPUT_FORMAT_MPEG_4 = 0,
    CAMERA2_MUXER_OUTPUT_FORMAT_WEBM = 1,
    CAMERA2_MUXER_OUTPUT_FORMAT_THREE_GPP = 2,
} camera2_muxer_output_format_t;

/**
 * Create a muxer writing into an open file.
 *
 * @param fd File descriptor open for writing; the muxer does not close it
 * @param format Container format
 * @param muxer Return location for the muxer, to free with
 *        camera2_muxer_destroy()
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_muxer_new(int fd,
                  camera2_muxer_output_format_t format,
                  camera2_muxer_t **muxer);

/**
 * Free a muxer.
 *
 * @param muxer Muxer to free, may be NULL
 */
void
camera2_muxer_destroy(camera2_muxer_t *muxer);

/**
 * Store how the video is to be rotated when played. Call before
 * camera2_muxer_start().
 *
 * @param muxer Muxer
 * @param degrees Clockwise rotation: 0, 90, 180 or 270
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_muxer_set_orientation_hint(camera2_muxer_t *muxer,
                                   int degrees);

/**
 * Add a track. Call before camera2_muxer_start().
 *
 * @param muxer Muxer
 * @param format The encoder's output format
 * @param track Return location for the track's index
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_muxer_add_track(camera2_muxer_t *muxer,
                        const camera2_media_format_t *format,
                        size_t *track);

/**
 * Start writing. Every track is added first.
 *
 * @param muxer Muxer
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_muxer_start(camera2_muxer_t *muxer);

/**
 * Finish the file. Without this its index is missing and it does not play.
 *
 * @param muxer Muxer
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_muxer_stop(camera2_muxer_t *muxer);

/**
 * Write an encoded buffer to a track.
 *
 * @param muxer Muxer
 * @param track Index from camera2_muxer_add_track()
 * @param data The encoded buffer
 * @param info Where the data is in the buffer, its timestamp and flags
 * @return CAMERA2_OK on success or a CAMERA2_ERROR_* value
 */
camera2_status_t
camera2_muxer_write_sample_data(camera2_muxer_t *muxer,
                                size_t track,
                                const uint8_t *data,
                                const camera2_codec_buffer_info_t *info);

/** @} */

/**
 * @defgroup video_profile Video profiles
 *
 * The vendor's recording settings for each camera, as Android's
 * CamcorderProfile gives them: read from the device's media profiles file,
 * such as /vendor/etc/media_profiles_V1_0.xml.
 * @{
 */

typedef struct camera2_video_profile {
    const char *mime;
    int32_t width;
    int32_t height;
    int32_t bit_rate;
    int32_t frame_rate;
} camera2_video_profile_t;

typedef struct camera2_video_profile_list {
    size_t count;
    camera2_video_profile_t *profiles;
} camera2_video_profile_list_t;

/**
 * Get the video profiles of a camera. 
 *
 * @param camera_id Camera, as camera2_manager_get_camera_ids() lists it
 * @param list Return location for the profiles, to free with
 *        camera2_video_profile_list_destroy(); empty if the file lists none
 *        for the camera
 * @return CAMERA2_OK on success, CAMERA2_ERROR_UNSUPPORTED
 */
camera2_status_t
camera2_video_profiles_get(const char *camera_id,
                           camera2_video_profile_list_t **list);

/**
 * Free a list of video profiles.
 *
 * @param list List to free, may be NULL
 */
void
camera2_video_profile_list_destroy(camera2_video_profile_list_t *list);

/** @} */

#endif /* CAMERA2_H */
