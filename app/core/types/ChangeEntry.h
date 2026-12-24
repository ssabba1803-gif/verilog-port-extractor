#pragma once
#include <string>

namespace vpe {
enum class ChangeKind { Added, Removed, DirectionChanged, WidthChanged };

inline const char* changeKindText(ChangeKind k) {
  if (k == ChangeKind::Added) { return "추가"; }
  if (k == ChangeKind::Removed) { return "삭제"; }
  if (k == ChangeKind::DirectionChanged) { return "방향 변경"; }
  return "폭 변경";
}

struct ChangeEntry {
  std::string moduleName;
  ChangeKind kind = ChangeKind::Added;
  std::string portName;
  std::string before;
  std::string after;
  std::string removedDescription;
};
}  // namespace vpe
