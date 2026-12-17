/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/*
 * still: take one photo and save it as a JPEG.
 *
 *   still <camera id> <output.jpg>                      auto exposure
 *   still <camera id> <output.jpg> <iso> <exposure ms>  manual exposure
 *
 * A preview runs first so auto exposure can settle, then one capture with
 * the still template is written to the file.
 */
#define G_LOG_DOMAIN "still"

#include <camera2/camera2.h>

#include <glib.h>
#include <time.h>
#include <pthread.h>
#include <stdlib.h>

/* Preview frames to wait at most for auto exposure to settle. */
#define MAX_PREVIEW_RESULTS 60

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

static bool manual;
static int preview_results;
static bool settled;
static bool have_result;
static bool failed;
static bool closed;
static GBytes *jpeg;

static int32_t reported_iso = -1;
static int64_t reported_exposure = -1;

static void
signal_locked(void)
{
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&lock);
}

static void
check(camera2_status_t status,
      const char *what)
{
    if (status != CAMERA2_OK) {
        g_warning("%s failed: %s", what, camera2_status_to_string(status));
        exit(1);
    }
}

/*
 * The supported output size of a format closest in area to the given one,
 * or the largest if area is 0.
 */
static void
pick_size(const camera2_metadata_t *characteristics,
          int32_t format,
          int32_t area,
          int32_t *width,
          int32_t *height)
{
    camera2_metadata_entry_t e;

    /* Used if the camera lists no size for the format. */
    *width = 640;
    *height = 480;

    if (camera2_metadata_get_entry(characteristics, CAMERA2_SCALER_AVAILABLE_STREAM_CONFIGURATIONS, &e) != CAMERA2_OK)
        return;

    bool found = false;
    int64_t best = 0;
    /* Each configuration is 4 numbers: format, width, height, input/output. */
    for (uint32_t i = 0; i + 3 < e.count; i += 4) {
        const int32_t *c = &e.data.i32[i];
        if (c[0] != format || c[3] != CAMERA2_SCALER_AVAILABLE_STREAM_CONFIGURATIONS_OUTPUT)
            continue;
        /* Lower is better: the distance to the area, or minus the size. */
        int64_t pixels = (int64_t)c[1] * c[2];
        int64_t score = area ? llabs(pixels - area) : -pixels;
        if (!found || score < best) {
            found = true;
            best = score;
            *width = c[1];
            *height = c[2];
        }
    }
}

/* Preview frames are only there for auto exposure: give them straight back. */
static void
on_preview_image(camera2_image_reader_t *reader,
                 void *user_data)
{
    (void)user_data;
    camera2_image_t *image = NULL;

    if (camera2_image_reader_acquire_latest_image(reader, &image) == CAMERA2_OK)
        camera2_image_destroy(image);
}

/* The photo: a JPEG image has one plane holding the compressed file. */
static void
on_jpeg_image(camera2_image_reader_t *reader,
              void *user_data)
{
    (void)user_data;
    camera2_image_t *image = NULL;
    uint8_t *data;
    int length;

    if (camera2_image_reader_acquire_next_image(reader, &image) != CAMERA2_OK)
        return;

    GBytes *bytes = NULL;
    if (camera2_image_get_plane_data(image, 0, &data, &length) == CAMERA2_OK)
        bytes = g_bytes_new(data, length);
    camera2_image_destroy(image);

    pthread_mutex_lock(&lock);
    if (!jpeg)
        jpeg = bytes;
    else if (bytes)
        g_bytes_unref(bytes);
    signal_locked();
}

static void
on_preview_completed(camera2_session_t *session,
                     camera2_request_t *request,
                     const camera2_metadata_t *result,
                     void *user_data)
{
    (void)session, (void)request, (void)user_data;
    camera2_metadata_entry_t e;
    uint8_t ae_state = 0;

    if (camera2_metadata_get_entry(result, CAMERA2_CONTROL_AE_STATE, &e) == CAMERA2_OK)
        ae_state = e.data.u8[0];

    pthread_mutex_lock(&lock);
    preview_results++;
    if (manual ? preview_results >= 5 :
        ae_state == CAMERA2_CONTROL_AE_STATE_CONVERGED ||
        ae_state == CAMERA2_CONTROL_AE_STATE_LOCKED ||
        ae_state == CAMERA2_CONTROL_AE_STATE_FLASH_REQUIRED)
        settled = true;
    signal_locked();
}

static void
on_still_completed(camera2_session_t *session,
                   camera2_request_t *request,
                   const camera2_metadata_t *result,
                   void *user_data)
{
    (void)session, (void)request, (void)user_data;
    camera2_metadata_entry_t e;

    pthread_mutex_lock(&lock);
    if (camera2_metadata_get_entry(result, CAMERA2_SENSOR_SENSITIVITY, &e) == CAMERA2_OK)
        reported_iso = e.data.i32[0];
    if (camera2_metadata_get_entry(result, CAMERA2_SENSOR_EXPOSURE_TIME, &e) == CAMERA2_OK)
        reported_exposure = e.data.i64[0];
    have_result = true;
    signal_locked();
}

static void
on_failed(camera2_session_t *session,
          camera2_request_t *request,
          const camera2_capture_failure_t *failure,
          void *user_data)
{
    (void)session, (void)request, (void)user_data;
    g_warning("capture failed (reason %d)", failure->reason);
    pthread_mutex_lock(&lock);
    failed = true;
    signal_locked();
}

static void
on_device_lost(camera2_device_t *device,
               void *user_data)
{
    (void)device, (void)user_data;
    g_warning("camera disconnected");
    pthread_mutex_lock(&lock);
    failed = true;
    signal_locked();
}

static void
on_device_error(camera2_device_t *device,
                camera2_device_error_t error,
                void *user_data)
{
    (void)device, (void)user_data;
    g_warning("camera error %d", error);
    pthread_mutex_lock(&lock);
    failed = true;
    signal_locked();
}

static void
on_session_closed(camera2_session_t *session,
                  void *user_data)
{
    (void)session, (void)user_data;
    pthread_mutex_lock(&lock);
    closed = true;
    signal_locked();
}

static void
wait_for(bool (*done)(void),
         int seconds)
{
    struct timespec deadline;
    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_sec += seconds;

    while (!done())
        if (pthread_cond_timedwait(&cond, &lock, &deadline) != 0)
            break;
}

static bool
preview_settled(void)
{
    return settled || failed || preview_results >= MAX_PREVIEW_RESULTS;
}

static bool
photo_arrived(void)
{
    return (have_result && jpeg) || failed;
}

static bool
session_closed(void)
{
    return closed;
}

/* Turn auto exposure off and use the given ISO and exposure. */
static void
set_manual_exposure(camera2_request_t *request,
                    int32_t iso,
                    int64_t exposure)
{
    uint8_t ae_mode = CAMERA2_CONTROL_AE_MODE_OFF;
    int64_t duration = exposure > 33333333 ? exposure : 33333333;

    check(camera2_request_set_entry_u8(request, CAMERA2_CONTROL_AE_MODE, 1, &ae_mode), "set AE mode");
    check(camera2_request_set_entry_i32(request, CAMERA2_SENSOR_SENSITIVITY, 1, &iso), "set ISO");
    check(camera2_request_set_entry_i64(request, CAMERA2_SENSOR_EXPOSURE_TIME, 1, &exposure), "set exposure");
    check(camera2_request_set_entry_i64(request, CAMERA2_SENSOR_FRAME_DURATION, 1, &duration), "set frame duration");
}

int
main(int argc,
     char **argv)
{
    if (argc != 3 && argc != 5) {
        g_printerr("usage: still <camera id> <output.jpg> [<iso> <exposure ms>]\n");
        return 2;
    }

    const char *camera_id = argv[1];
    const char *path = argv[2];
    manual = argc == 5;
    int32_t iso = manual ? atoi(argv[3]) : 0;
    double exposure_ms = manual ? atof(argv[4]) : 0;
    int64_t exposure = (int64_t)(exposure_ms * 1e6); /* ms -> ns */

    camera2_manager_t *manager = camera2_manager_new();
    if (!manager) {
        g_warning("camera2_manager_new failed");
        return 1;
    }

    /* 1. Sizes: a small preview for auto exposure, the largest JPEG for the photo. */
    int32_t preview_width, preview_height, photo_width, photo_height, orientation = 0;
    camera2_metadata_t *characteristics = NULL;
    camera2_metadata_entry_t e;
    check(camera2_manager_get_characteristics(manager, camera_id, &characteristics), "get_characteristics");
    pick_size(characteristics, CAMERA2_IMAGE_FORMAT_YUV_420_888, 640 * 480, &preview_width, &preview_height);
    pick_size(characteristics, CAMERA2_IMAGE_FORMAT_JPEG, 0, &photo_width, &photo_height);
    if (camera2_metadata_get_entry(characteristics, CAMERA2_SENSOR_ORIENTATION, &e) == CAMERA2_OK)
        orientation = e.data.i32[0];
    camera2_metadata_destroy(characteristics);

    g_message("camera %s, preview %dx%d, photo %dx%d", camera_id, preview_width, preview_height,
              photo_width, photo_height);

    /* 2. Two image readers: preview frames and the JPEG. */
    camera2_image_reader_t *preview_reader = NULL, *photo_reader = NULL;
    camera2_window_t *preview_window = NULL, *photo_window = NULL;
    check(camera2_image_reader_new(preview_width, preview_height, CAMERA2_IMAGE_FORMAT_YUV_420_888, 4,
                                   &preview_reader), "image_reader_new (preview)");
    check(camera2_image_reader_new(photo_width, photo_height, CAMERA2_IMAGE_FORMAT_JPEG, 2, &photo_reader),
          "image_reader_new (photo)");
    camera2_image_listener_t preview_listener = { .on_image_available = on_preview_image };
    camera2_image_listener_t photo_listener = { .on_image_available = on_jpeg_image };
    check(camera2_image_reader_set_image_listener(preview_reader, &preview_listener), "set_image_listener (preview)");
    check(camera2_image_reader_set_image_listener(photo_reader, &photo_listener), "set_image_listener (photo)");
    check(camera2_image_reader_get_window(preview_reader, &preview_window), "get_window (preview)");
    check(camera2_image_reader_get_window(photo_reader, &photo_window), "get_window (photo)");

    /* 3. Open the camera. */
    camera2_device_listener_t device_listener = {
        .on_disconnected = on_device_lost,
        .on_error = on_device_error,
    };
    camera2_device_t *device = NULL;
    check(camera2_manager_open_camera(manager, camera_id, &device_listener, &device), "open_camera");

    /* 4. Capture session with both windows as outputs. */
    camera2_session_output_container_t *outputs = NULL;
    camera2_session_output_t *preview_output = NULL, *photo_output = NULL;
    check(camera2_session_output_container_new(&outputs), "output_container_new");
    check(camera2_session_output_new(preview_window, &preview_output), "session_output_new (preview)");
    check(camera2_session_output_new(photo_window, &photo_output), "session_output_new (photo)");
    check(camera2_session_output_container_add(outputs, preview_output), "output_container_add (preview)");
    check(camera2_session_output_container_add(outputs, photo_output), "output_container_add (photo)");

    camera2_session_listener_t session_listener = { .on_closed = on_session_closed };
    camera2_session_t *session = NULL;
    check(camera2_device_create_capture_session(device, outputs, &session_listener, &session), "create_capture_session");

    /* 5. Preview request to the preview window, photo request to the JPEG window. */
    camera2_request_t *preview = NULL, *photo = NULL;
    camera2_output_target_t *preview_target = NULL, *photo_target = NULL;
    check(camera2_device_create_capture_request(device, CAMERA2_TEMPLATE_PREVIEW, &preview), "create_capture_request (preview)");
    check(camera2_device_create_capture_request(device, CAMERA2_TEMPLATE_STILL_CAPTURE, &photo), "create_capture_request (photo)");
    check(camera2_output_target_new(preview_window, &preview_target), "output_target_new (preview)");
    check(camera2_output_target_new(photo_window, &photo_target), "output_target_new (photo)");
    check(camera2_request_add_target(preview, preview_target), "add_target (preview)");
    check(camera2_request_add_target(photo, photo_target), "add_target (photo)");

    uint8_t quality = 95;
    check(camera2_request_set_entry_u8(photo, CAMERA2_JPEG_QUALITY, 1, &quality), "set JPEG quality");
    check(camera2_request_set_entry_i32(photo, CAMERA2_JPEG_ORIENTATION, 1, &orientation), "set JPEG orientation");

    if (manual) {
        set_manual_exposure(preview, iso, exposure);
        set_manual_exposure(photo, iso, exposure);
        g_message("manual: iso %d, exposure %s ms", iso, argv[4]);
    } else {
        g_message("auto exposure");
    }

    /* 6. Run the preview until auto exposure settles, at most 3 seconds. */
    camera2_capture_listener_t preview_listener_cb = {
        .on_completed = on_preview_completed,
        .on_failed = on_failed,
    };
    check(camera2_session_set_repeating_request(session, &preview_listener_cb, 1, &preview, NULL), "set_repeating_request");

    pthread_mutex_lock(&lock);
    wait_for(preview_settled, 3);
    int got_preview = preview_results;
    bool got_settled = settled;
    pthread_mutex_unlock(&lock);
    g_message("%d preview frames, exposure %s", got_preview, got_settled ? "settled" : "not settled");

    /* 7. Take the photo. The preview keeps running. */
    camera2_capture_listener_t photo_listener_cb = {
        .on_completed = on_still_completed,
        .on_failed = on_failed,
    };
    check(camera2_session_capture(session, &photo_listener_cb, 1, &photo, NULL), "capture");

    pthread_mutex_lock(&lock);
    wait_for(photo_arrived, 5 + (int)(exposure_ms / 1000));
    GBytes *photo_bytes = jpeg ? g_bytes_ref(jpeg) : NULL;
    bool got_result = have_result;
    pthread_mutex_unlock(&lock);

    /* 8. Tear down. The session is freed by the library after on_closed. */
    camera2_session_stop_repeating(session);
    camera2_session_close(session);
    pthread_mutex_lock(&lock);
    wait_for(session_closed, 5);
    pthread_mutex_unlock(&lock);

    camera2_device_close(device);
    camera2_request_destroy(preview);
    camera2_request_destroy(photo);
    camera2_output_target_destroy(preview_target);
    camera2_output_target_destroy(photo_target);
    camera2_session_output_destroy(preview_output);
    camera2_session_output_destroy(photo_output);
    camera2_session_output_container_destroy(outputs);
    camera2_image_reader_destroy(preview_reader);
    camera2_image_reader_destroy(photo_reader);
    camera2_manager_destroy(manager);

    /* 9. Save the photo. */
    if (!photo_bytes) {
        g_warning("no photo received");
        return 1;
    }

    gsize size;
    const char *data = g_bytes_get_data(photo_bytes, &size);
    GError *error = NULL;
    bool saved = g_file_set_contents(path, data, size, &error);
    if (!saved) {
        g_warning("cannot write %s: %s", path, error->message);
        g_error_free(error);
    } else if (got_result) {
        g_message("saved %s, %zu bytes, iso %d, exposure %.3f ms", path, size, reported_iso,
                  reported_exposure / 1e6);
    } else {
        g_message("saved %s, %zu bytes", path, size);
    }

    g_bytes_unref(photo_bytes);
    if (jpeg)
        g_bytes_unref(jpeg);
    return saved ? 0 : 1;
}
