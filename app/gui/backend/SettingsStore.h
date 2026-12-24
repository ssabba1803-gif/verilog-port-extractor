#pragma once
#include <QSettings>
#include <QString>
#include <QStringList>

class SettingsStore {
 public:
  SettingsStore();
  QStringList lastIncludeDirs() const;
  QString definesText() const;
  QString paramsText() const;
  QString profileName() const;
  int llmTimeoutSec() const;
  QString lastDir() const;
  void setIncludeDirs(const QStringList& v);
  void setDefinesText(const QString& v);
  void setParamsText(const QString& v);
  void setProfileName(const QString& v);
  void setLlmTimeoutSec(int v);
  void setLastDir(const QString& v);

 private:
  QSettings s_;
};
