#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace vpe {
struct SourceSnapshot {
  std::string text;
  std::vector<std::string> lines;
  std::vector<size_t> starts;
};
std::shared_ptr<const SourceSnapshot> sourceSnapshotFor(
    const std::string& path);
}  // namespace vpe
