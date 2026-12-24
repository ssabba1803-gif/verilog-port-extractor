#include "FileLockChecker.h"
#include <filesystem>

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace vpe {
#ifdef _WIN32
namespace {
bool sharingViolation(DWORD err) {
  if (err == ERROR_FILE_NOT_FOUND) { return false; }
  return err == ERROR_SHARING_VIOLATION || err == ERROR_LOCK_VIOLATION;
}
}  // namespace

bool isFileLocked(const std::string& path) {
  std::filesystem::path p =
      std::filesystem::path(std::u8string(path.begin(), path.end()));
  HANDLE h = CreateFileW(p.c_str(), GENERIC_READ | GENERIC_WRITE,
                         0, nullptr, OPEN_EXISTING,
                         FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) { return sharingViolation(GetLastError()); }
  CloseHandle(h);
  return false;
}
#else
namespace {
// -2: 파일 없음, -1: 열 수 없음, >=0: 연 fd
int tryOpen(const std::string& path) {
  int fd = ::open(path.c_str(), O_RDWR);
  if (fd >= 0) { return fd; }
  std::error_code ec;
  if (!std::filesystem::exists(path, ec)) { return -2; }
  return ::open(path.c_str(), O_RDONLY);
}
}  // namespace

bool isFileLocked(const std::string& path) {
  int fd = tryOpen(path);
  if (fd == -2) { return false; }
  if (fd < 0) { return true; }
  int rc = ::flock(fd, LOCK_EX | LOCK_NB);
  if (rc == 0) { ::flock(fd, LOCK_UN); }
  ::close(fd);
  return rc != 0;
}
#endif
}  // namespace vpe
