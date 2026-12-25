#include "TimeStamp.h"
#include <chrono>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <random>
#include <string>
#include "PathUtil.h"
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif

namespace vpe {
namespace {
void fillLocal(std::tm& tm, std::time_t t) {
#ifdef _WIN32
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
}

std::tm localNow() {
  std::time_t t = std::time(nullptr);
  std::tm tm{};
  fillLocal(tm, t);
  return tm;
}

std::string two(int v) {
  if (v < 10) { return "0" + std::to_string(v); }
  return std::to_string(v);
}

int currentPid() {
#ifdef _WIN32
  return _getpid();
#else
  return static_cast<int>(getpid());
#endif
}

std::string uniqueToken(int attempt) {
  using namespace std::chrono;
  auto now = system_clock::now();
  std::time_t t = system_clock::to_time_t(now);
  std::tm tm{};
  fillLocal(tm, t);
  auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
  unsigned seed = static_cast<unsigned>(now.time_since_epoch().count());
  std::mt19937 gen(seed ^ (static_cast<unsigned>(attempt) * 2654435761u));
  char hex[8];
  std::snprintf(hex, sizeof(hex), "%04x",
                static_cast<unsigned>(gen() & 0xFFFFu));
  std::string ms3 = std::to_string(1000 + static_cast<int>(ms.count()));
  return "vpe_" + formatStamp(tm) + "_" + ms3.substr(1) + "_" +
         std::to_string(currentPid()) + "_" + hex;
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

std::string makeUniqueTempDir(const std::string& base) {
  namespace fs = std::filesystem;
  std::error_code ec;
  // base는 UTF-8 경로다(Windows 한글 사용자 이름 포함).
  fs::create_directories(pathFromUtf8(base), ec);
  for (int attempt = 0; attempt < 64; ++attempt) {
    std::string dir = base + "/" + uniqueToken(attempt);
    std::error_code made;
    if (fs::create_directory(pathFromUtf8(dir), made)) { return dir; }
  }
  return "";
}
}  // namespace vpe
