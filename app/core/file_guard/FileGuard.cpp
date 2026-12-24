#include "FileGuard.h"
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

namespace vpe {
namespace {
std::filesystem::path toPath(const std::string& s) {
  return std::filesystem::path(std::u8string(s.begin(), s.end()));
}
}  // namespace

bool moveReplace(const std::string& src, const std::string& dst,
                 std::string& error) {
#ifdef _WIN32
  if (MoveFileExW(toPath(src).c_str(), toPath(dst).c_str(),
                  MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)) {
    return true;
  }
  error = "파일 이동 실패: " + dst;
  return false;
#else
  std::error_code ec;
  std::filesystem::rename(toPath(src), toPath(dst), ec);
  if (ec) {
    error = "파일 이동 실패: " + dst + " (" + ec.message() + ")";
    return false;
  }
  return true;
#endif
}

bool moveExclusive(const std::string& src, const std::string& dst,
                   std::string& error) {
#ifdef _WIN32
  if (MoveFileExW(toPath(src).c_str(), toPath(dst).c_str(),
                  MOVEFILE_COPY_ALLOWED)) {
    return true;
  }
  error = "파일 이동 실패(대상 존재 또는 잠김): " + dst;
  return false;
#else
  if (::link(toPath(src).c_str(), toPath(dst).c_str()) != 0) {
    error = "파일 이동 실패(대상 존재 또는 잠김): " + dst;
    return false;
  }
  std::error_code ec;
  std::filesystem::remove(toPath(src), ec);
  if (ec) {
    std::filesystem::remove(toPath(dst));
    error = "임시 파일 정리 실패: " + src + " (" + ec.message() + ")";
    return false;
  }
  return true;
#endif
}

bool fileExists(const std::string& path) {
  std::error_code ec;
  return std::filesystem::exists(toPath(path), ec);
}

bool removeFile(const std::string& path) {
  std::error_code ec;
  return std::filesystem::remove(toPath(path), ec);
}
}  // namespace vpe
