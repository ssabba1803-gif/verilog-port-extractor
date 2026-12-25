#include "AppController.h"

void AppController::searchPorts(const QString& text) {
  selectedRows_.clear();
  preview_->setSearch(text);
}

QString AppController::firstErrorMessage() {
  for (const vpe::Diagnostic& d : result_.diagnostics) {
    if (d.severity == vpe::Severity::Error) {
      return QString::fromStdString(d.message) + "\n" +
             QString::fromStdString(d.fixHint);
    }
  }
  return "알 수 없는 오류";
}

void AppController::openModuleChoice() {
  moduleChoiceOpen_ = true;
  candidates_.clear();
  for (const std::string& c : result_.candidateModules) {
    candidates_ << QString::fromStdString(c);
  }
  for (const vpe::ModuleInfo& m : result_.modules) {
    candidates_ << QString::fromStdString(m.name);
  }
  pushUi();
}
