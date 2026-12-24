#pragma once

#include <string>
#include <cctype>

inline std::string redactUrl(std::string const &url) {
    std::string clean = url.substr(0, url.find_first_of("?#"));
    bool cut = clean.size() != url.size();
    size_t scheme = clean.find("://");
    size_t path = clean.find('/', scheme == std::string::npos ? 0 : scheme + 3);
    if (path == std::string::npos)
        path = clean.size();
    std::string result = clean.substr(0, path);
    size_t at = result.rfind('@');
    if (at != std::string::npos && scheme != std::string::npos)
        result.erase(scheme + 3, at - scheme - 2);
    while (path < clean.size()) {
        size_t next = clean.find('/', path + 1);
        if (next == std::string::npos)
            next = clean.size();
        result += next - path > 33 ? "/<redacted>" : clean.substr(path, next - path);
        path = next;
    }
    return cut ? result + "?<redacted>" : result;
}

inline std::string redactHeader(std::string const &name, std::string const &value) {
    std::string key;
    for (char c : name)
        key += (char) std::tolower((unsigned char) c);
    for (const char *safe : {"user-agent", "content-type", "content-encoding", "content-length", "accept", "accept-encoding", "accept-language", "range", "x-xbl-contract-version"}) {
        if (key == safe)
            return value;
    }
    return "<redacted>";
}
