/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */
#define G_LOG_DOMAIN "open"

#include <camera2/camera2.h>

#include <glib.h>
#include <stdlib.h>
#include <unistd.h>

static void on_disconnected(camera2_device_t *device, void *user_data)
{
    g_message("%s: disconnected (user_data %s)", camera2_device_get_id(device), (const char *)user_data);
}

static void on_error(camera2_device_t *device, camera2_device_error_t error, void *user_data)
{
    g_message("%s: error %d (user_data %s)", camera2_device_get_id(device), error, (const char *)user_data);
}

int main(int argc, char **argv)
{
    if (argc != 2 && argc != 3)
    {
        g_printerr("usage: open <camera id> [seconds]\n");
        return 2;
    }

    int seconds = argc == 3 ? atoi(argv[2]) : 3;
    camera2_manager_t *manager = camera2_manager_new();

    if (!manager)
    {
        g_warning("camera2_manager_new failed");
        return 1;
    }

    camera2_device_listener_t listener = {
        .user_data = "hello",
        .on_disconnected = on_disconnected,
        .on_error = on_error,
    };

    camera2_device_t *device = NULL;
    camera2_status_t status = camera2_manager_open_camera(manager, argv[1], &listener, &device);

    if (status != CAMERA2_OK)
    {
        g_warning("camera2_manager_open_camera failed: %s", camera2_status_to_string(status));
        camera2_manager_destroy(manager);
        return 1;
    }

    g_message("opened camera %s, keeping it open for %d s", camera2_device_get_id(device), seconds);
    sleep(seconds);

    status = camera2_device_close(device);
    g_message("closed: %s", camera2_status_to_string(status));
    camera2_manager_destroy(manager);
    return 0;
}
