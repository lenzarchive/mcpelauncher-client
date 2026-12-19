#pragma once

#ifdef _WIN32
#include <libc_shim_abi.h>
struct ClientHostFnTag {};
template <typename R, typename... A>
inline void* operator%(ClientHostFnTag, R (*fn)(A...)) {
    return shim::abi::wrap_fwd(fn);
}
#define HOSTFN ClientHostFnTag() %
#define SYSV_FN __attribute__((sysv_abi))
#else
#define HOSTFN (void*)
#define SYSV_FN
#endif
