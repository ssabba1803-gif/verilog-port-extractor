#include "AppController.h"
#include <QFileInfo>
#include "ConfigText.h"

AppController::AppController(QObject* parent) : QObject(parent) {
  preview_ = new PreviewModel(this);
  resetSteps();
  definesText_ = settings_.definesText();
  paramsText_ = settings_.paramsText();
  statusText_ = "Verilog(.v) 파일을 선택하거나 끌어다 놓으세요";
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
  m["moduleLabel"] = moduleLabel_;
  m["moduleNames"] = moduleNames_;
  m["progressPercent"] = progressPercent_;
  m["logText"] = logText_;
  m["copyNote"] = copyNote_;
  m["moduleChoiceOpen"] = moduleChoiceOpen_;
  m["candidates"] = candidates_;
  m["definesText"] = definesText_;
  m["paramsText"] = paramsText_;
  m["hasInput"] = !inputPath_.isEmpty();
  return m;
}

QObject* AppController::portsModel() const { return preview_; }

vpe::ExtractConfig AppController::buildConfig(const QString& path) const {
  vpe::ExtractConfig cfg;
  cfg.inputFiles = {path.toStdString()};
  cfg.defines = vpe::parseDefineItems(definesText_);
  cfg.parameterOverrides = vpe::parseParamItems(paramsText_);
  return cfg;
}

void AppController::pushUi() { emit uiChanged(); }

void AppController::appendLog(const QString& line) {
  logLines_ << line;
  while (logLines_.size() > 200) { logLines_.removeFirst(); }
  logText_ = logLines_.join("\n");
}
