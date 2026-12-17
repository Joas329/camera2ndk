/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/*
 * Opens the device's libcamera2ndk.so, libmediandk.so and libnativewindow.so
 * through libhybris and starts a binder thread pool, once the first time any
 * forwarded function is called. ndk_symbol() then looks functions up in them.
 */
#define G_LOG_DOMAIN "camera2ndk"

#include "private.h"

#include <dlfcn.h>
#include <glib.h>
#include <pthread.h>
#include <hybris/common/binding.h>

static pthread_once_t load_once = PTHREAD_ONCE_INIT;

static void *handles[3]; /* indexed by enum ndk_lib */

static void start_binder_thread_pool(void)
{
    void *binder = android_dlopen("libbinder_ndk.so", RTLD_LAZY);
    if (!binder) {
        g_warning("cannot open libbinder_ndk.so: %s", android_dlerror());
        return;
    }

    void (*start)(void) = (void (*)(void))android_dlsym(binder, "ABinderProcess_startThreadPool");
    if (!start) {
        g_warning("libbinder_ndk.so has no ABinderProcess_startThreadPool");
        return;
    }
    start();
}

static void load(void)
{
    void *camera = android_dlopen("libcamera2ndk.so", RTLD_LAZY);

    if (!camera) {
        g_warning("cannot open libcamera2ndk.so: %s", android_dlerror());
        return;
    }

    void *media = android_dlopen("libmediandk.so", RTLD_LAZY);
    if (!media) {
        g_warning("cannot open libmediandk.so: %s", android_dlerror());
        return;
    }

    handles[NDK_CAMERA] = camera;
    handles[NDK_MEDIA] = media;
    g_debug("loaded libcamera2ndk.so and libmediandk.so");

    handles[NDK_NATIVEWINDOW] = android_dlopen("libnativewindow.so", RTLD_LAZY);
    if (!handles[NDK_NATIVEWINDOW])
        g_warning("cannot open libnativewindow.so: %s", android_dlerror());

    start_binder_thread_pool();
}

void *ndk_symbol(enum ndk_lib lib, const char *symbol)
{
    pthread_once(&load_once, load);

    void *address = handles[lib] ? android_dlsym(handles[lib], symbol) : NULL;
    if (!address)
        g_debug("%s not found", symbol);

    return address;
}
