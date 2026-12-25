#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace vpe {
struct SourceSnapshot {
  std::string text;
  std::string clean;  // 주석·문자열을 공백으로 가린 같은 길이 사본
  std::vector<std::string> lines;
  std::vector<size_t> starts;
};
std::shared_ptr<const SourceSnapshot> sourceSnapshotFor(
    const std::string& path);
}  // namespace vpe
