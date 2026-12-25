#include "AppController.h"
#include <QFileInfo>

namespace {
QString fromStd(const std::string& s) {
  return QString::fromStdString(s);
}
}  // namespace

void AppController::chooseModule(const QString& name) {
  if (busy_) { return; }
  moduleChoiceOpen_ = false;
  config_ = buildConfig(inputPath_);
  config_.topModules = {name.toStdString()};
  resetSteps();
  screen_ = "progress";
  startWorker(inputPath_, config_);
}

void AppController::recompute() {
  if (busy_ || inputPath_.isEmpty()) { return; }
  vpe::ExtractConfig cfg = buildConfig(inputPath_);
  for (const vpe::ModuleInfo& m : result_.modules) {
    cfg.topModules.push_back(m.name);
  }
  config_ = cfg;
  resetSteps();
  screen_ = "progress";
  startWorker(inputPath_, config_);
}

void AppController::reset() {
  if (busy_) { return; }
  screen_ = "drop";
  inputPath_.clear();
  result_ = vpe::ExtractResult{};
  preview_->setPorts({});
  errorText_.clear();
  warningText_.clear();
  moduleChoiceOpen_ = false;
  excelPath_.clear();
  folderPath_.clear();
  canSave_ = false;
  selectedRows_.clear();
  copyNote_.clear();
  resetSteps();
  statusText_ = "파일을 선택하거나 끌어다 놓으세요";
  pushUi();
  emit stepsChanged();
}

void AppController::applyResult() {
  moduleNames_.clear();
  for (const vpe::ModuleInfo& m : result_.modules) {
    moduleNames_ << fromStd(m.name);
  }
  currentModule_ = 0;
  selectedRows_.clear();
  copyNote_.clear();
  if (!result_.modules.empty()) {
    preview_->setPorts(result_.modules[0].ports);
    moduleLabel_ = fromStd(result_.modules[0].name) + " · 포트 " +
        QString::number(result_.modules[0].ports.size()) + "개";
  }
  excelPath_ = fromStd(result_.outputs.xlsx);
  folderPath_ = QFileInfo(inputPath_).absolutePath();
  int warns = 0;
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity == vpe::Severity::Warning) { ++warns; }
  }
  warningText_ = warns > 0
      ? QString("경고 %1건 — 미리보기를 확인하고 필요하면 [Excel 저장]")
            .arg(warns) : "";
  statusText_ = result_.status == "ok" ? "완료" : "경고 있음";
}

void AppController::showModule(int index) {
  if (index < 0 || index >= static_cast<int>(result_.modules.size())) {
    return;
  }
  currentModule_ = index;
  selectedRows_.clear();
  copyNote_.clear();
  const vpe::ModuleInfo& m = result_.modules[index];
  preview_->setPorts(m.ports);
  moduleLabel_ = fromStd(m.name) + " · 포트 " +
      QString::number(m.ports.size()) + "개";
  pushUi();
}
