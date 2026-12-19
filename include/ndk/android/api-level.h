/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/*
 * Minimal stub of bionic's android/api-level.h. NdkMediaCodec.h includes it
 * for the API level names used in its availability annotations, which are
 * no-ops outside Android (see ndk_compat.h).
 */
#ifndef ANDROID_API_LEVEL_STUB_H
#define ANDROID_API_LEVEL_STUB_H

#include "ndk_compat.h"

#define __ANDROID_API_T__ 33
#define __ANDROID_API_U__ 34

#endif /* ANDROID_API_LEVEL_STUB_H */

