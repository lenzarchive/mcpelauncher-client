#pragma once

#include <cstdint>
#include <string>

namespace win_util {
uint64_t totalMemory();
uint64_t freeMemory();
void openUri(const std::string& uri);
}  // namespace win_util
