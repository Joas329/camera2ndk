#ifndef PRIVATE_H
#define PRIVATE_H

#include "ndk_compat.h"
#include <camera/NdkCameraManager.h>
#include <camera/NdkCameraMetadata.h>
#include <media/NdkImageReader.h>

#define EXPORT __attribute__((visibility("default"))) // Only EXPORT visible

/* One function pointer per NDK function, named after it and typed from
 * the NDK header's declaration. Filled by loader.c. NULL if the device
 * does not provide that function. */
struct ndk_table {
#define NDK_SYMBOL(lib, name) __typeof__(&name) name;
#include "ndk_symbols.h"
#undef NDK_SYMBOL
};

extern struct ndk_table ndk;

/* Loads the device libraries once, on first use. */
void ndk_ensure_loaded(void);

/* The Android libraries functions are forwarded to. */
enum ndk_lib {
    NDK_CAMERA, /* libcamera2ndk.so */
    NDK_MEDIA,  /* libmediandk.so */
};

/* Address of `symbol` in the device library `lib`, loading the libraries
 * on first use. NULL if the device does not provide it. */
void *ndk_symbol(enum ndk_lib lib, const char *symbol);

// Define an exported function that forwards to the device's NDK, or returns "fail" if the device does not provide it.
#define FORWARD(lib, ret, fail, name, params, args) \
    EXPORT ret name params \
    { \
        static __typeof__(&name) fn; \
        if (!fn) \
            fn = (__typeof__(&name))ndk_symbol(lib, #name); \
        if (!fn) \
            return fail; \
        return fn args; \
    }

// Same for functions returning void: a missing one does nothing.
#define FORWARD_VOID(lib, name, params, args) \
    EXPORT void name params \
    { \
        static __typeof__(&name) fn; \
        if (!fn) \
            fn = (__typeof__(&name))ndk_symbol(lib, #name); \
        if (fn) \
            fn args; \
    }

#endif /* PRIVATE_H */