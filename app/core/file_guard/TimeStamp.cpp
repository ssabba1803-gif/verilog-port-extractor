#include "TimeStamp.h"

namespace vpe {
namespace {
std::tm localNow() {
  std::time_t t = std::time(nullptr);
  std::tm tm{};
#ifdef _WIN32
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
  return tm;
}

std::string two(int v) {
  if (v < 10) { return "0" + std::to_string(v); }
  return std::to_string(v);
}
}  // namespace

std::string formatStamp(const std::tm& tm) {
  return std::to_string(tm.tm_year + 1900) + two(tm.tm_mon + 1) +
         two(tm.tm_mday) + "_" + two(tm.tm_hour) + two(tm.tm_min) +
         two(tm.tm_sec);
}

std::string formatDisplay(const std::tm& tm) {
  return std::to_string(tm.tm_year + 1900) + "-" + two(tm.tm_mon + 1) +
         "-" + two(tm.tm_mday) + " " + two(tm.tm_hour) + ":" +
         two(tm.tm_min) + ":" + two(tm.tm_sec);
}

std::string nowStamp() { return formatStamp(localNow()); }
std::string nowDisplay() { return formatDisplay(localNow()); }
}  // namespace vpe
