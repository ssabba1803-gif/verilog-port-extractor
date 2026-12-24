#include "LlmStatusText.h"

namespace vpe {
std::string llmStatusText(LlmStatus status) {
  if (status == LlmStatus::Checking) { return "점검 중"; }
  if (status == LlmStatus::Passed) { return "일치"; }
  if (status == LlmStatus::Mismatch) { return "불일치-확인 필요"; }
  if (status == LlmStatus::Failed) { return "실패"; }
  return "건너뜀";
}
}  // namespace vpe
