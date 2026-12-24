#include "SourceSnapshot.h"
#include <filesystem>
#include <fstream>
#include <mutex>
#include <unordered_map>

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
  std::ifstream in(path);
  std::string line;
  while (std::getline(in, line)) {
    value->starts.push_back(value->text.size());
    value->lines.push_back(line);
    value->text += line;
    value->text.push_back('\n');
  }
  if (!in.good() && !in.eof()) { return {}; }
  return value;
}
}  // namespace
std::shared_ptr<const SourceSnapshot> sourceSnapshotFor(
    const std::string& path) {
  std::error_code ec;
  auto size = std::filesystem::file_size(path, ec);
  auto time = std::filesystem::last_write_time(path, ec);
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
