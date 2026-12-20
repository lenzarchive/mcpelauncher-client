#pragma once

#ifdef _WIN32
#include <mcpelauncher/win32_jni.h>
#define GUEST_CALL(fn, ...) win32jni::callGuest(reinterpret_cast<void *>(fn), __VA_ARGS__)
#else
#define GUEST_CALL(fn, ...) (fn)(__VA_ARGS__)
#endif
