#pragma once
#include <cstddef>
#include <string>

namespace vpe {
bool isSuppressedKeyword(const std::string& text, size_t position);
}  // namespace vpe
