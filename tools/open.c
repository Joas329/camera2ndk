/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

#include <camera2/camera2.h>

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void on_disconnected(camera2_device_t *device, void *user_data)
{
    printf("%s: disconnected (user_data %s)\n", camera2_device_get_id(device), (const char *)user_data);
}

static void on_error(camera2_device_t *device, camera2_device_error_t error, void *user_data)
{
    printf("%s: error %d (user_data %s)\n", camera2_device_get_id(device), error, (const char *)user_data);
}

int main(int argc, char **argv)
{
    if (argc != 2 && argc != 3)
    {
        fprintf(stderr, "usage: open <camera id> [seconds]\n");
        return 2;
    }

    int seconds = argc == 3 ? atoi(argv[2]) : 3;
    camera2_manager_t *manager = camera2_manager_new();

    if (!manager)
    {
        fprintf(stderr, "camera2_manager_new failed (run with CAMERA2NDK_HYBRIS_DEBUG=1)\n");
        return 1;
    }

    camera2_device_listener_t listener = {
        .user_data = "hello",
        .on_disconnected = on_disconnected,
        .on_error = on_error,
    };

    camera2_device_t *device = NULL;
    camera_status_t status = camera2_manager_open_camera(manager, argv[1], &listener, &device);

    if (status != ACAMERA_OK)
    {
        fprintf(stderr, "camera2_manager_open_camera failed: %d\n", status);
        camera2_manager_destroy(manager);
        return 1;
    }

    printf("opened camera %s, keeping it open for %d s\n", camera2_device_get_id(device), seconds);
    sleep(seconds);

    status = camera2_device_close(device);
    printf("closed: %d\n", status);
    camera2_manager_destroy(manager);
    return 0;
}