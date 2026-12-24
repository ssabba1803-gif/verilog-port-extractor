#include "SettingsStore.h"
#include <QVariant>

SettingsStore::SettingsStore() : s_() {}

QString SettingsStore::definesText() const {
  return s_.value("advanced/defines").toString();
}

QString SettingsStore::paramsText() const {
  return s_.value("advanced/parameters").toString();
}

QString SettingsStore::lastDir() const {
  return s_.value("lastDir").toString();
}

void SettingsStore::setDefinesText(const QString& v) {
  s_.setValue("advanced/defines", v);
}

void SettingsStore::setParamsText(const QString& v) {
  s_.setValue("advanced/parameters", v);
}

void SettingsStore::setLastDir(const QString& v) { s_.setValue("lastDir", v); }
