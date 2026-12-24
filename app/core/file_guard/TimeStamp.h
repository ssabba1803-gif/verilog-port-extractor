#pragma once
#include <ctime>
#include <string>

namespace vpe {
std::string formatStamp(const std::tm& tm);
std::string formatDisplay(const std::tm& tm);
std::string nowStamp();
std::string nowDisplay();
}  // namespace vpe
