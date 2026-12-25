#include "SourceSnapshot.h"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <unordered_map>
#include "SourceSanitizer.h"
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace {
struct Cached {
  std::shared_ptr<const SourceSnapshot> value;
  uintmax_t size = 0;
  std::filesystem::file_time_type time{};
};
std::mutex cacheMutex;
std::unordered_map<std::string, Cached> cache;
std::shared_ptr<const SourceSnapshot> readSnapshot(const std::string& path) {
  auto value = std::make_shared<SourceSnapshot>();
  // slang과 같은 원본 바이트를 본다(Windows 한글 경로·CRLF 유지).
  std::ifstream in(pathFromUtf8(path), std::ios::binary);
  std::string line;
  while (std::getline(in, line)) {
    value->starts.push_back(value->text.size());
    value->lines.push_back(line);
    value->text += line;
    value->text.push_back('\n');
  }
  if (!in.good() && !in.eof()) { return {}; }
  value->clean = sanitizeSource(value->text);
  return value;
}
}  // namespace
std::shared_ptr<const SourceSnapshot> sourceSnapshotFor(
    const std::string& path) {
  std::error_code ec;
  auto size = std::filesystem::file_size(pathFromUtf8(path), ec);
  auto time = std::filesystem::last_write_time(pathFromUtf8(path), ec);
  std::lock_guard<std::mutex> lock(cacheMutex);
  auto it = cache.find(path);
  if (it != cache.end() && it->second.size == size &&
      it->second.time == time) {
    return it->second.value;
  }
  auto value = readSnapshot(path);
  if (!value) { return {}; }
  cache[path] = {value, size, time};
  return value;
}
}  // namespace vpe
