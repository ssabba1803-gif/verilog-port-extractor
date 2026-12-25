#pragma once
#include <cstddef>
#include <string>

namespace vpe {
namespace slangdetail {
namespace srcscan {
bool ident(char c);
std::string bracketsBetween(const std::string& text, size_t a, size_t b);
size_t exactName(const std::string& line, const std::string& name,
                 size_t column);
size_t lastDeclKeyword(const std::string& clean, size_t before);
}  // namespace srcscan
}  // namespace slangdetail
}  // namespace vpe
