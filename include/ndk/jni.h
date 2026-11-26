/*
 * Minimal JNI type stub. Only ACameraMetadata_fromCameraMetadata() uses JNI
 * and it is not available outside an Android runtime.
 */
#ifndef JNI_STUB_H
#define JNI_STUB_H

typedef struct _jobject *jobject;
#ifdef __cplusplus
struct _JNIEnv;
typedef _JNIEnv JNIEnv;
#else
struct JNINativeInterface;
typedef const struct JNINativeInterface *JNIEnv;
#endif

#endif /* JNI_STUB_H */
