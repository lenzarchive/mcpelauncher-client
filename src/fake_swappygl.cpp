#include "win_compat.h"
#include "fake_swappygl.h"

void FakeSwappyGL::initHooks(std::vector<mcpelauncher_hook_t>& hooks) {
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_init", HOSTFN +[]() -> bool { return true; }});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_destroy", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_getFenceTimeoutNS", HOSTFN +[]() -> uint64_t { return 0; }});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_getRefreshPeriodNanos", HOSTFN +[]() -> uint64_t { return 0; }});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_getSupportedRefreshPeriodsNS", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_getSwapIntervalNS", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_getUseAffinity", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_isEnabled", HOSTFN +[]() -> bool { return true; }});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_setBufferStuffingFixWait", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_setFenceTimeoutNS", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_setSwapIntervalNS", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_setUseAffinity", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_setWindow", HOSTFN +[]() -> bool { return true; }});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_enableFramePacing", HOSTFN +[]() -> void {}});
    hooks.emplace_back(mcpelauncher_hook_t{"SwappyGL_swap", HOSTFN +[](EGLDisplay display, EGLSurface surface) -> bool { return fake_egl::eglSwapBuffers(display, surface); }});
    // 1.21.90 weak symbols for APerformanceHint reporting when fps limiter is enabled
    // TODO refactor this code and implement native performance hint reporting
    hooks.emplace_back(mcpelauncher_hook_t{"APerformanceHint_getManager", HOSTFN +[]() -> void* { return nullptr; }});
    hooks.emplace_back(mcpelauncher_hook_t{"APerformanceHint_closeSession", HOSTFN +[]() {  }});
    hooks.emplace_back(mcpelauncher_hook_t{"APerformanceHint_createSession", HOSTFN +[]() -> void* { return nullptr; }});
    hooks.emplace_back(mcpelauncher_hook_t{"APerformanceHint_reportActualWorkDuration", HOSTFN +[]() {  }});
}