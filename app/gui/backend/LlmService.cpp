#include "LlmService.h"
#include <QStringList>
#include "../../core/llm/LlmChecker.h"

vpe::LlmCheckResult llmResultFromMap(const QVariantMap& m) {
  vpe::LlmCheckResult r;
  r.moduleName = m.value("module").toString().toStdString();
  r.status = static_cast<vpe::LlmStatus>(m.value("status").toInt());
  r.model = m.value("model").toString().toStdString();
  r.summary = m.value("summary").toString().toStdString();
  r.detail = m.value("detail").toString().toStdString();
  for (const QString& e : m.value("errors").toStringList()) {
    r.errors.push_back(e.toStdString());
  }
  for (const QString& w : m.value("warnings").toStringList()) {
    r.warnings.push_back(w.toStdString());
  }
  return r;
}

QVariantMap llmResultToMap(const vpe::LlmCheckResult& r) {
  QVariantMap m;
  QStringList errs;
  QStringList warns;
  for (const std::string& e : r.errors) { errs << QString::fromStdString(e); }
  for (const std::string& w : r.warnings) {
    warns << QString::fromStdString(w);
  }
  m["module"] = QString::fromStdString(r.moduleName);
  m["status"] = static_cast<int>(r.status);
  m["model"] = QString::fromStdString(r.model);
  m["summary"] = QString::fromStdString(r.summary);
  m["detail"] = QString::fromStdString(r.detail);
  m["errors"] = errs;
  m["warnings"] = warns;
  return m;
}

LlmService::LlmService(QObject* parent) : QObject(parent) {}

LlmService::~LlmService() {
  if (thread_ != nullptr) { thread_->wait(); }
}

void LlmService::cancel() {
  if (transport_) { transport_->cancel(); }
}

void LlmService::start(const vpe::LlmProfile& profile, const QString& apiKey,
                       const std::vector<vpe::ModuleInfo>& modules,
                       const std::vector<std::string>& warnings,
                       int timeoutSec, int chunkLimit) {
  transport_ = std::make_shared<QtLlmTransport>();
  std::string key = apiKey.toStdString();
  vpe::LlmProfile prof = profile;
  prof.timeoutSec = timeoutSec;
  thread_ = QThread::create([this, prof, key, modules, warnings,
                             chunkLimit] {
    QVariantList all;
    for (size_t i = 0; i < modules.size(); ++i) {
      vpe::LlmPromptInput input;
      input.moduleName = modules[i].name;
      input.ports = modules[i].ports;
      input.warnings = warnings;
      vpe::LlmCheckResult r = vpe::runLlmCheck(
          *transport_, prof, key, input,
          static_cast<size_t>(chunkLimit));
      QVariantMap m = llmResultToMap(r);
      all.append(m);
      emit moduleFinished(static_cast<int>(i), m);
    }
    emit allFinished(all);
  });
  connect(thread_, &QThread::finished, thread_, &QObject::deleteLater);
  thread_->start();
}
