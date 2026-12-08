/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/*
 * stream: open a camera, stream YUV frames into an image reader and print
 * what the camera reports for each frame.
 *
 *   stream <camera id> <empty> auto exposure
 *   stream <camera id> <iso> <exposure ms>  manual exposure
 */

#include <camera2/camera2.h>

#include <time.h>
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define WANTED_RESULTS 30

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

static int results;
static int frames;
static bool failed;
static bool closed;

static void
signal_locked(void)
{
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&lock);
}

static void
check(int status,
      const char *what)
{
    if (status != 0) {
        fprintf(stderr, "stream: %s failed: %d\n", what, status);
        exit(1);
    }
}

static double
mean_luma(const camera2_image_t *image)
{
    int32_t width, height, row_stride;
    uint8_t *data;
    int length;

    if (camera2_image_get_width(image, &width) != AMEDIA_OK ||
        camera2_image_get_height(image, &height) != AMEDIA_OK ||
        camera2_image_get_plane_row_stride(image, 0, &row_stride) != AMEDIA_OK ||
        camera2_image_get_plane_data(image, 0, &data, &length) != AMEDIA_OK)
        return -1;

    /* Plane 0 of YUV_420_888 is Y, one byte per pixel, rows are row_stride bytes apart, which can be more than width. */
    uint64_t sum = 0, count = 0;
    for (int32_t y = 0; y < height; y += 4) {
        const uint8_t *row = data + (size_t)y * row_stride;
        for (int32_t x = 0; x < width; x += 4) {
            sum += row[x];
            count++;
        }
    }
    return count ? (double)sum / count : -1;
}

static void
on_image_available(camera2_image_reader_t *reader,
                   void *user_data)
{
    (void)user_data;

    /* Every acquired image has to be destroyed, or the reader runs out of buffers and the camera stops delivering frames. */
    camera2_image_t *image = NULL;
    if (camera2_image_reader_acquire_latest_image(reader, &image) != AMEDIA_OK)
        return;

    double luma = mean_luma(image);
    camera2_image_destroy(image);

    pthread_mutex_lock(&lock);
    if (frames < WANTED_RESULTS)
        printf("image %-4d  mean Y %6.1f\n", frames, luma);
    frames++;
    pthread_mutex_unlock(&lock);
}

/* The supported YUV output size closest in area to 640x480. */
static void
pick_size(const camera2_metadata_t *characteristics,
          int32_t *width,
          int32_t *height)
{
    camera2_metadata_entry_t e;

    /* Lets try to fetch a size that no camera supports, so that we can see if the code handles this gracefully. */
    *width = 1000;
    *height = 700;

    if (camera2_metadata_get_entry(characteristics, ACAMERA_SCALER_AVAILABLE_STREAM_CONFIGURATIONS, &e) != ACAMERA_OK)
        return;

    int32_t best = -1;
    /* Each configuration is 4 numbers: format, width, height, input/output. */
    for (uint32_t i = 0; i + 3 < e.count; i += 4) {
        const int32_t *c = &e.data.i32[i];
        if (c[0] != CAMERA2_IMAGE_FORMAT_YUV_420_888 || c[3] != ACAMERA_SCALER_AVAILABLE_STREAM_CONFIGURATIONS_OUTPUT)
            continue;
        int32_t diff = abs(c[1] * c[2] - 640 * 480);
        if (best < 0 || diff < best) {
            best = diff;
            *width = c[1];
            *height = c[2];
        }
    }
}

static void
on_completed(camera2_session_t *session,
             camera2_request_t *request,
             const camera2_metadata_t *result,
             void *user_data)
{
    (void)session, (void)request, (void)user_data;

    camera2_metadata_entry_t e;
    int64_t frame = -1, exposure = -1, duration = -1;
    int32_t iso = -1;

    if (camera2_metadata_get_entry(result, ACAMERA_SYNC_FRAME_NUMBER, &e) == ACAMERA_OK)
        frame = e.data.i64[0];
    if (camera2_metadata_get_entry(result, ACAMERA_SENSOR_SENSITIVITY, &e) == ACAMERA_OK)
        iso = e.data.i32[0];
    if (camera2_metadata_get_entry(result, ACAMERA_SENSOR_EXPOSURE_TIME, &e) == ACAMERA_OK)
        exposure = e.data.i64[0];
    if (camera2_metadata_get_entry(result, ACAMERA_SENSOR_FRAME_DURATION, &e) == ACAMERA_OK)
        duration = e.data.i64[0];

    pthread_mutex_lock(&lock);
    if (results < WANTED_RESULTS)
        printf("frame %-4lld  iso %-5d  exposure %8.3f ms  frame duration %8.3f ms\n",
               (long long)frame, iso, exposure / 1e6, duration / 1e6);
    results++;
    signal_locked();
}

static void
on_failed(camera2_session_t *session,
          camera2_request_t *request,
          const camera2_capture_failure_t *failure,
          void *user_data)
{
    (void)session, (void)request, (void)user_data;
    printf("frame %-4lld  capture failed (reason %d)\n", (long long)failure->frame_number, failure->reason);
}

static void
on_sequence_ended(camera2_session_t *session,
                  int sequence_id,
                  void *user_data)
{
    (void)session, (void)user_data;
    printf("sequence %d ended\n", sequence_id);
}

static void
on_sequence_completed(camera2_session_t *session,
                      int sequence_id,
                      int64_t frame_number,
                      void *user_data)
{
    (void)frame_number;
    on_sequence_ended(session, sequence_id, user_data);
}

static void
on_device_lost(camera2_device_t *device,
               void *user_data)
{
    (void)device, (void)user_data;
    fprintf(stderr, "stream: camera disconnected\n");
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
    fprintf(stderr, "stream: camera error %d\n", error);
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
enough_results(void)
{
    return results >= WANTED_RESULTS || failed;
}

static bool
session_closed(void)
{
    return closed;
}

int
main(int argc, 
    char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: copy <camera id>\n");
        return 2;
    }
    const char *camera_id = argv[1];

    camera2_manager_t *manager = camera2_manager_new();
    if (!manager) {
        fprintf(stderr, "stream: camera2_manager_new failed\n");
        return 1;
    }

    /* 1) Pick a frame size the camera supports. */
    int32_t width, height;
    camera2_metadata_t *characteristics = NULL;
    check(camera2_manager_get_characteristics(manager, camera_id, &characteristics), "get_characteristics");
    pick_size(characteristics, &width, &height);
    camera2_metadata_destroy(characteristics);

    printf("camera %s supports %dx%d\n", camera_id, width, height);

    /* 2) Image reader: the queue frames are written into. */
    camera2_image_reader_t *reader = NULL;
    check(camera2_image_reader_new(width, height, CAMERA2_IMAGE_FORMAT_YUV_420_888, 4, &reader), "image_reader_new");
    camera2_image_listener_t image_listener = { .on_image_available = on_image_available };
    check(camera2_image_reader_set_image_listener(reader, &image_listener), "set_image_listener");
    camera2_window_t *window = NULL;
    check(camera2_image_reader_get_window(reader, &window), "get_window");

    /* 3) Open the camera */
    camera2_device_listener_t device_listener = {
        .on_disconnected = on_device_lost,
        .on_error = on_device_error,
    };
    camera2_device_t *device = NULL;
    check(camera2_manager_open_camera(manager, camera_id, &device_listener, &device), "open_camera");

    /* 4. Capture session with the reader's window as its only output. */
    camera2_session_output_container_t *outputs = NULL;
    camera2_session_output_t *output = NULL;
    check(camera2_session_output_container_new(&outputs), "output_container_new");
    check(camera2_session_output_new(window, &output), "session_output_new");
    check(camera2_session_output_container_add(outputs, output), "output_container_add");

    camera2_session_listener_t session_listener = { .on_closed = on_session_closed };
    camera2_session_t *session = NULL;
    check(camera2_device_create_capture_session(device, outputs, &session_listener, &session), "create_capture_session");

    /* 5. Preview request that sends frames to the reader. */
    camera2_request_t *request = NULL;
    camera2_output_target_t *target = NULL;
    check(camera2_device_create_capture_request(device, CAMERA2_TEMPLATE_PREVIEW, &request), "create_capture_request");
    check(camera2_output_target_new(window, &target), "output_target_new");
    check(camera2_request_add_target(request, target), "add_target");

    if (argc != 4) {
        fprintf(stderr, "usage: stream <camera id> [<iso> <exposure ms>]\n");
        return 2;
    }
    bool manual = argc == 4;
    if (manual) {
        uint8_t ae_mode = ACAMERA_CONTROL_AE_MODE_OFF;
        int32_t iso = atoi(argv[2]);
        int64_t exposure = (int64_t)(atof(argv[3]) * 1e6); /* ms -> ns */
        int64_t duration = exposure > 33333333 ? exposure : 33333333;
        check(camera2_request_set_entry_u8(request, ACAMERA_CONTROL_AE_MODE, 1, &ae_mode), "set AE mode");
        check(camera2_request_set_entry_i32(request, ACAMERA_SENSOR_SENSITIVITY, 1, &iso), "set ISO");
        check(camera2_request_set_entry_i64(request, ACAMERA_SENSOR_EXPOSURE_TIME, 1, &exposure), "set exposure");
        check(camera2_request_set_entry_i64(request, ACAMERA_SENSOR_FRAME_DURATION, 1, &duration), "set frame duration");
        printf("camera %s, %dx%d, manual: iso %d, exposure %s ms\n\n", camera_id, width, height, iso, argv[3]);
    } else {
        printf("camera %s, %dx%d, auto exposure\n\n", camera_id, width, height);
    }

    /* 6. Stream. Results and frames arrive on binder threads. */
    camera2_capture_listener_t capture_listener = {
        .on_completed = on_completed,
        .on_failed = on_failed,
        .on_sequence_completed = on_sequence_completed,
        .on_sequence_aborted = on_sequence_ended,
    };
    int sequence_id;
    check(camera2_session_set_repeating_request(session, &capture_listener, 1, &request, &sequence_id), "set_repeating_request");
    printf("sequence %d started\n", sequence_id);

    /* 7. Wait for WANTED_RESULTS results, at most 10 seconds. */
    pthread_mutex_lock(&lock);
    wait_for(enough_results, 10);
    int got_results = results, got_frames = frames;
    pthread_mutex_unlock(&lock);

    /* 8. Tear down. The session is freed by the library after on_closed. */
    camera2_session_stop_repeating(session);
    camera2_session_close(session);
    pthread_mutex_lock(&lock);
    wait_for(session_closed, 5);
    bool got_closed = closed;
    pthread_mutex_unlock(&lock);

    camera2_device_close(device);
    camera2_request_destroy(request);
    camera2_output_target_destroy(target);
    camera2_session_output_destroy(output);
    camera2_session_output_container_destroy(outputs);
    camera2_image_reader_destroy(reader);
    camera2_manager_destroy(manager);

    printf("\n%d results, %d frames, session %s\n", got_results, got_frames, got_closed ? "closed" : "NOT closed");
    return got_results >= WANTED_RESULTS ? 0 : 1;
}
