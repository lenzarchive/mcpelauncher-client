#pragma once

#include <curl/curl.h>
#include <string>

inline void useBundledCa(CURL *curl) {
#ifdef _WIN32
    char path[MAX_PATH];
    DWORD size = GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (size == 0 || size >= MAX_PATH)
        return;
    std::string bundle(path, size);
    bundle.resize(bundle.find_last_of("\\/") + 1);
    bundle += "ca-bundle.crt";
    if (GetFileAttributesA(bundle.c_str()) != INVALID_FILE_ATTRIBUTES)
        curl_easy_setopt(curl, CURLOPT_CAINFO, bundle.c_str());
#endif
}
