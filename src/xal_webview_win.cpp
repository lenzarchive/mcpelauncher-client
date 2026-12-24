#include "xal_webview_win.h"
#include <log.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOGDI
#define NOGDI
#endif
#include <windows.h>

std::string XalWebViewWin::show(std::string starturl, std::string endurlprefix) {
    if (endurlprefix.empty() || (starturl + endurlprefix).find('"') != std::string::npos) {
        Log::error("XalWebView", "Refusing invalid login URL");
        return std::string();
    }
    wchar_t module[MAX_PATH];
    DWORD size = GetModuleFileNameW(nullptr, module, MAX_PATH);
    if (size == 0 || size >= MAX_PATH)
        return std::string();
    std::wstring helper(module, size);
    helper.resize(helper.find_last_of(L"\\/") + 1);
    helper += L"msa-ui-qt.exe";
    std::wstring command = L"\"" + helper + L"\" --xal \"" + std::wstring(starturl.begin(), starturl.end()) +
            L"\" \"" + std::wstring(endurlprefix.begin(), endurlprefix.end()) + L"\"";

    SECURITY_ATTRIBUTES attributes = {sizeof(attributes), nullptr, TRUE};
    HANDLE read, write;
    if (!CreatePipe(&read, &write, &attributes, 0))
        return std::string();
    SetHandleInformation(read, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdOutput = write;
    PROCESS_INFORMATION process = {};
    BOOL started = CreateProcessW(helper.c_str(), &command[0], nullptr, nullptr, TRUE, 0, nullptr, nullptr,
            &startup, &process);
    CloseHandle(write);
    if (!started) {
        Log::error("XalWebView", "Could not start msa-ui-qt.exe: %lu", GetLastError());
        CloseHandle(read);
        return std::string();
    }
    std::string result;
    char buffer[1024];
    DWORD count;
    while (ReadFile(read, buffer, sizeof(buffer), &count, nullptr) && count > 0)
        result.append(buffer, count);
    CloseHandle(read);
    WaitForSingleObject(process.hProcess, INFINITE);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return result;
}
