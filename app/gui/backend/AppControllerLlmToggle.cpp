#include "AppController.h"
#include "../../core/llm/LlmStatusText.h"

void AppController::markLlmSkipped(const QString& status) {
  llmStatus_ = status;
  llmBadge_ = "건너뜀";
  llmBadgeKind_ = "skipped";
  llmSummary_ = status;
  llmCancelable_ = false;
  setStep(6, "skipped");
  appendLog("LLM 점검 건너뜀: " + status);
  pushUi();
  emit stepsChanged();
}

void AppController::refreshLlmBadge() {
  if (result_.llmResults.empty()) { return; }
  bool checking = false, mismatch = false, failed = false, passed = false;
  for (const vpe::LlmCheckResult& r : result_.llmResults) {
    if (r.status == vpe::LlmStatus::Checking) { checking = true; continue; }
    if (r.status == vpe::LlmStatus::Mismatch) { mismatch = true; continue; }
    if (r.status == vpe::LlmStatus::Failed) { failed = true; continue; }
    if (r.status == vpe::LlmStatus::Passed) { passed = true; }
  }
  if (checking) { llmBadge_ = "점검 중"; llmBadgeKind_ = "checking"; }
  else if (mismatch) { llmBadge_ = "불일치-확인 필요"; llmBadgeKind_ = "warning"; }
  else if (failed) { llmBadge_ = "실패"; llmBadgeKind_ = "warning"; }
  else if (passed) { llmBadge_ = "일치"; llmBadgeKind_ = "ok"; }
  else { llmBadge_ = "건너뜀"; llmBadgeKind_ = "skipped"; }
  int idx = currentModule_;
  if (idx < 0 || idx >= static_cast<int>(result_.llmResults.size())) {
    idx = 0;
  }
  const vpe::LlmCheckResult& cur = result_.llmResults[idx];
  llmSummary_ = QString::fromStdString(cur.summary);
  if (llmSummary_.isEmpty()) {
    llmSummary_ = QString::fromStdString(vpe::llmStatusText(cur.status));
  }
}

void AppController::stopLlmByUser() {
  if (result_.modules.empty() || result_.status == "error") { return; }
  if (!llmCancelable_ && !result_.llmResults.empty()) { return; }
  if (llmCancelable_) { cancelLlm(); }
  markLlmSkipped("건너뜀 (사용자 끔)");
}

void AppController::applyLlmToggle(bool on) {
  llmToggle_ = on;
  settings_.setLlmEnabled(on);
  if (!on) { stopLlmByUser(); pushUi(); return; }
  if (result_.modules.empty() || result_.status == "error") {
    pushUi();
    return;
  }
  if (llmCancelable_ || !result_.llmResults.empty()) { pushUi(); return; }
  startLlm();
}
