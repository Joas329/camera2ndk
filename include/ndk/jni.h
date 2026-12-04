/*
 * SPDX-License-Identifier: LGPL-2.1-or-later
 * Copyright (C) 2026 Furi Labs
 * Copyright (C) 2026 Joaquin Philco <joaquin@furilabs.com>
 */

/*
 * Minimal JNI type stub. Only ACameraMetadata_fromCameraMetadata() uses JNI
 * and it is not available outside an Android runtime.
 */
#ifndef JNI_STUB_H
#define JNI_STUB_H

typedef struct _jobject *jobject;

struct JNINativeInterface;
typedef const struct JNINativeInterface *JNIEnv;

#endif /* JNI_STUB_H */