/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/*
 * Opens the device's libcamera2ndk.so and libmediandk.so through libhybris
 * and starts a binder thread pool, once the first time any forwarded
 * function is called. ndk_symbol() then looks functions up in them.
 */
#include "private.h"

#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <hybris/common/binding.h>

static pthread_once_t load_once = PTHREAD_ONCE_INIT;

static void *handles[2]; /* indexed by enum ndk_lib */
static bool debug;

static void start_binder_thread_pool(void)
{
    void *binder = android_dlopen("libbinder_ndk.so", RTLD_LAZY);
    if (!binder) {
        fprintf(stderr, "camera2ndk: cannot open libbinder_ndk.so: %s\n", android_dlerror());
        return;
    }

    void (*start)(void) = (void (*)(void))android_dlsym(binder, "ABinderProcess_startThreadPool");
    if (!start) {
        fprintf(stderr, "camera2ndk: libbinder_ndk.so has no ABinderProcess_startThreadPool\n");
        return;
    }
    start();
}

static void load(void)
{
    debug = getenv("CAMERA2NDK_HYBRIS_DEBUG") != NULL;

    void *camera = android_dlopen("libcamera2ndk.so", RTLD_LAZY);

    if (!camera) {
        fprintf(stderr, "camera2ndk: cannot open libcamera2ndk.so: %s\n", android_dlerror());
        return;
    }

    void *media = android_dlopen("libmediandk.so", RTLD_LAZY);
    if (!media) {
        fprintf(stderr, "camera2ndk: cannot open libmediandk.so: %s\n", android_dlerror());
        return;
    }

    handles[NDK_CAMERA] = camera;
    handles[NDK_MEDIA] = media;

    start_binder_thread_pool();
}

void *ndk_symbol(enum ndk_lib lib, const char *symbol)
{
    pthread_once(&load_once, load);

    void *fn = handles[lib] ? android_dlsym(handles[lib], symbol) : NULL;
    if (debug)
        fprintf(stderr, "camera2ndk: %-45s %s\n", symbol, fn ? "ok" : "MISSING");
    return fn;
}
