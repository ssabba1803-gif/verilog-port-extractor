#include <QStringList>
#include "LlmService.h"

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
