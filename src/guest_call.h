#pragma once

#ifdef _WIN32
#include <mcpelauncher/win32_jni.h>
#define GUEST_CALL(fn, ...) win32jni::callGuest(reinterpret_cast<void *>(fn), ##__VA_ARGS__)
#define GUEST_ENV(env) win32jni::wrapEnv((JNIEnv *)(env))
#else
#define GUEST_CALL(fn, ...) (fn)(__VA_ARGS__)
#define GUEST_ENV(env) ((JNIEnv *)(env))
#endif
#define GUEST_BOOL(fn, ...) ((GUEST_CALL(fn, ##__VA_ARGS__) & 0xff) != 0)
