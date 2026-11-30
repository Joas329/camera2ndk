#ifndef CAMERA2_H
#define CAMERA2_H

#include <stdbool.h>
#include <stdint.h>

#include <camera/NdkCameraError.h>
#include <camera/NdkCameraMetadataTags.h>

#ifdef __cplusplus
extern "C" {
#endif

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

camera_status_t camera2_metadata_get_entry(const camera2_metadata_t *metadata, uint32_t tag, camera2_metadata_entry_t *entry);
void camera2_metadata_destroy(camera2_metadata_t *metadata);

/***********/
/* Manager */
/***********/
struct camera2_manager;
typedef struct camera2_manager camera2_manager_t;

typedef struct camera2_id_list {
    int count;
    char **ids;
} camera2_id_list_t;

camera2_manager_t *camera2_manager_new(void);
void camera2_manager_destroy(camera2_manager_t *manager);

camera_status_t camera2_manager_get_camera_ids(camera2_manager_t *manager, camera2_id_list_t **ids);
void camera2_id_list_destroy(camera2_id_list_t *ids);

// Static information about a camera. Free with camera2_metadata_destroy().
camera_status_t camera2_manager_get_characteristics(camera2_manager_t *manager, const char *camera_id, camera2_metadata_t **characteristics);

/**********/
/* Device */
/**********/
struct camera2_device;
typedef struct camera2_device camera2_device_t;

// Same values as Android's ERROR_CAMERA_*.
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
    void (*on_error)(camera2_device_t *device, camera2_device_error_t error, void *user_data);
} camera2_device_listener_t;

// Open a camera. Close it with camera2_device_close().
camera_status_t camera2_manager_open_camera(camera2_manager_t *manager, const char *camera_id, const camera2_device_listener_t *listener, camera2_device_t **device);
camera_status_t camera2_device_close(camera2_device_t *device);
const char *camera2_device_get_id(const camera2_device_t *device);

#ifdef __cplusplus
}
#endif

#endif /* CAMERA2_H */
