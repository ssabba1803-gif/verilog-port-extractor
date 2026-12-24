#pragma once
#include <string>

namespace vpe {
std::string jsonQuote(const std::string& s);
std::string jsonEscape(const std::string& s);
}  // namespace vpe
