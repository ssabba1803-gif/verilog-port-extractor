#include "AppController.h"
#include "../../core/file_guard/TimeStamp.h"
#include "../../core/llm/LlmStatusText.h"
#include "LlmService.h"

void AppController::startLlm() {
  if (!llmToggle_) { markLlmSkipped("건너뜀 (사용자 끔)"); return; }
  if (profiles_.empty() || config_.profileName.empty()) {
    markLlmSkipped("건너뜀 (LLM 프로필 없음)");
    return;
  }
  const vpe::LlmProfile& prof = profiles_[profileIndex_];
  if (prof.model.empty()) {
    markLlmSkipped("건너뜀 (모델 이름 없음)");
    return;
  }
#ifdef VPE_COMPANY_PC
  if (prof.allowRemote || prof.isRemote()) {
    markLlmSkipped("건너뜀 (회사 PC는 원격 LLM 금지)");
    return;
  }
#endif
  QString key = apiKeyFor(profileIndex_);
  if (prof.needsApiKey && key.isEmpty()) {
    markLlmSkipped("건너뜀 (API 키 없음)");
    return;
  }
  std::vector<std::string> warnings;
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity == vpe::Severity::Warning) {
      warnings.push_back(d.message);
    }
  }
  result_.llmResults.assign(result_.modules.size(), vpe::LlmCheckResult{});
  for (size_t i = 0; i < result_.modules.size(); ++i) {
    result_.llmResults[i].moduleName = result_.modules[i].name;
    result_.llmResults[i].model = prof.model;
    result_.llmResults[i].status = vpe::LlmStatus::Checking;
  }
  llmStatus_ = "점검 중";
  llmBadge_ = "점검 중";
  llmBadgeKind_ = "checking";
  llmSummary_ = QString("모듈 %1개 LLM 점검 중 (저장 전에도 결과는 갱신됩니다)")
      .arg(result_.modules.size());
  llmCancelable_ = true;
  setStep(6, "progress");
  appendLog("LLM 점검 시작: " + QString::fromStdString(prof.model));
  pushUi();
  emit stepsChanged();
  llm_ = new LlmService(this);
  connect(llm_, &LlmService::moduleFinished, this,
          &AppController::onLlmModule);
  connect(llm_, &LlmService::allFinished, this, &AppController::onLlmAll);
  llm_->start(prof, key, result_.modules, warnings, config_.llmTimeoutSec,
              config_.chunkCharLimit);
}
