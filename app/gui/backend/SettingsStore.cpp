#include "SettingsStore.h"
#include <QVariant>

SettingsStore::SettingsStore() : s_() {}

QStringList SettingsStore::lastIncludeDirs() const {
  return s_.value("advanced/includeDirs").toStringList();
}

QString SettingsStore::definesText() const {
  return s_.value("advanced/defines").toString();
}

QString SettingsStore::paramsText() const {
  return s_.value("advanced/parameters").toString();
}

QString SettingsStore::profileName() const {
  return s_.value("llm/profileName").toString();
}

int SettingsStore::llmTimeoutSec() const {
  return s_.value("llm/timeoutSec", 300).toInt();
}

bool SettingsStore::llmEnabled() const {
  return s_.value("llm/enabled", true).toBool();
}

QString SettingsStore::lastDir() const {
  return s_.value("lastDir").toString();
}

void SettingsStore::setIncludeDirs(const QStringList& v) {
  s_.setValue("advanced/includeDirs", v);
}

void SettingsStore::setDefinesText(const QString& v) {
  s_.setValue("advanced/defines", v);
}

void SettingsStore::setParamsText(const QString& v) {
  s_.setValue("advanced/parameters", v);
}

void SettingsStore::setProfileName(const QString& v) {
  s_.setValue("llm/profileName", v);
}

void SettingsStore::setLlmTimeoutSec(int v) {
  s_.setValue("llm/timeoutSec", v);
}

void SettingsStore::setLlmEnabled(bool v) {
  s_.setValue("llm/enabled", v);
}

void SettingsStore::setLastDir(const QString& v) { s_.setValue("lastDir", v); }
