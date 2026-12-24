#pragma once

namespace vpe {
// 비트 폭 계산의 내부 상태. Resolved만 숫자 폭으로 확정한다.
enum class WidthState { Resolved, Unresolved, Invalid, Unsupported };

inline const char* widthStateText(WidthState s) {
  if (s == WidthState::Resolved) { return "resolved"; }
  if (s == WidthState::Unresolved) { return "unresolved"; }
  if (s == WidthState::Invalid) { return "invalid"; }
  return "unsupported";
}
}  // namespace vpe
