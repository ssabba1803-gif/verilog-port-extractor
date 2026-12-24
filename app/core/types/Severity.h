#pragma once
namespace vpe {
enum class Severity { Info, Warning, Error };

inline const char* severityText(Severity s) {
  if (s == Severity::Error) { return "오류"; }
  if (s == Severity::Warning) { return "경고"; }
  return "정보";
}
}  // namespace vpe
