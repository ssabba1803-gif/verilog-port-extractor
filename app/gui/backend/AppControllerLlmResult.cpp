#include "AppController.h"
#include "../../core/file_guard/TimeStamp.h"
#include "../../core/llm/LlmStatusText.h"
#include "LlmService.h"

void AppController::onLlmModule(int index, const QVariantMap& map) {
  vpe::LlmCheckResult r = llmResultFromMap(map);
  if (index >= 0 && index < static_cast<int>(result_.llmResults.size())) {
    result_.llmResults[index] = r;
  }
  appendLog("LLM " + QString::fromStdString(r.moduleName) + ": " +
            QString::fromStdString(vpe::llmStatusText(r.status)));
  refreshLlmBadge();
  pushUi();
}

void AppController::onLlmAll(const QVariantList& list) {
  Q_UNUSED(list);
  llmCancelable_ = false;
  if (!llmToggle_) { markLlmSkipped("건너뜀 (사용자 끔)"); return; }
  int passed = 0, mismatch = 0, failed = 0, skipped = 0;
  for (const vpe::LlmCheckResult& r : result_.llmResults) {
    if (r.status == vpe::LlmStatus::Passed) { ++passed; continue; }
    if (r.status == vpe::LlmStatus::Mismatch) { ++mismatch; continue; }
    if (r.status == vpe::LlmStatus::Failed) { ++failed; continue; }
    ++skipped;
  }
  QString text = QString("일치 %1 · 불일치 %2 · 실패 %3 · 건너뜀 %4")
      .arg(passed).arg(mismatch).arg(failed).arg(skipped);
  llmStatus_ = text;
  refreshLlmBadge();
  bool bad = mismatch > 0 || failed > 0;
  setStep(6, bad ? "warning" : (skipped > 0 ? "skipped" : "done"));
  std::string note;
  if (result_.saved && !vpe::rewriteAfterLlm(config_, result_,
                                             vpe::nowStamp(), note)) {
    appendLog("LLM 점검 후 재저장 실패: " + QString::fromStdString(note));
  }
  if (!note.empty()) {
    appendLog(QString::fromStdString(note));
    llmStatus_ += " · " + QString::fromStdString(note);
  }
  if (result_.saved) {
    excelPath_ = QString::fromStdString(result_.outputs.xlsx);
  }
  pushUi();
  emit stepsChanged();
}

void AppController::cancelLlm() {
  if (llm_ == nullptr) { return; }
  llm_->cancel();
  llmCancelable_ = false;
  llmStatus_ = "취소됨";
  setStep(6, "skipped");
  pushUi();
  emit stepsChanged();
}
