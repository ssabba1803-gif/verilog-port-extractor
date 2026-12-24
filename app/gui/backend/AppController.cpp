#include "AppController.h"
#include <QFileInfo>
#include "../../core/llm/UrlHost.h"
#include "ConfigText.h"

AppController::AppController(QObject* parent) : QObject(parent) {
  preview_ = new PreviewModel(this);
  resetSteps();
  includeDirs_ = settings_.lastIncludeDirs().join("\n");
  definesText_ = settings_.definesText();
  paramsText_ = settings_.paramsText();
  timeoutSec_ = vpe::clampTimeoutSec(settings_.llmTimeoutSec());
  llmToggle_ = settings_.llmEnabled();
  loadProfilesFromDisk();
  statusText_ = "Verilog/SystemVerilog 파일을 선택하거나 끌어다 놓으세요";
}

AppController::~AppController() {
  if (worker_ != nullptr) { worker_->wait(); }
}

QVariantMap AppController::ui() const {
  QVariantMap m;
  m["screen"] = screen_;
  m["busy"] = busy_;
  m["statusText"] = statusText_;
  m["errorText"] = errorText_;
  m["warningText"] = warningText_;
  m["canSave"] = canSave_;
  m["saved"] = result_.saved;
  m["excelPath"] = excelPath_;
  m["folderPath"] = folderPath_;
  m["llmStatus"] = llmStatus_;
  m["llmBadge"] = llmBadge_;
  m["llmBadgeKind"] = llmBadgeKind_;
  m["llmSummary"] = llmSummary_;
  m["llmEnabled"] = llmToggle_;
  m["llmCancelable"] = llmCancelable_;
  m["moduleLabel"] = moduleLabel_;
  m["moduleNames"] = moduleNames_;
  m["progressPercent"] = progressPercent_;
  m["logText"] = logText_;
  m["connectionStatus"] = connectionStatus_;
  m["moduleChoiceOpen"] = moduleChoiceOpen_;
  m["candidates"] = candidates_;
  m["profileIndex"] = profileIndex_;
  m["serverUrl"] = serverUrl_;
  m["modelName"] = modelName_;
  m["timeoutSec"] = timeoutSec_;
  m["remoteProfile"] = remoteProfile_;
  m["includeDirs"] = includeDirs_;
  m["definesText"] = definesText_;
  m["paramsText"] = paramsText_;
  m["profileNames"] = profiles();
  return m;
}

QObject* AppController::portsModel() const { return preview_; }

vpe::ExtractConfig AppController::buildConfig(const QString& path) const {
  vpe::ExtractConfig cfg;
  cfg.inputFiles = {path.toStdString()};
  cfg.includeDirs = vpe::splitItemLines(includeDirs_);
  cfg.defines = vpe::parseDefineItems(definesText_);
  cfg.parameterOverrides = vpe::parseParamItems(paramsText_);
  cfg.llmTimeoutSec = timeoutSec_;
  cfg.chunkCharLimit = 6000;
  if (!profiles_.empty()) {
    cfg.profileName = profiles_[profileIndex_].name;
    cfg.llmEnabled = llmToggle_;
  }
  return cfg;
}

void AppController::pushUi() { emit uiChanged(); }

void AppController::appendLog(const QString& line) {
  logLines_ << line;
  while (logLines_.size() > 200) { logLines_.removeFirst(); }
  logText_ = logLines_.join("\n");
}
