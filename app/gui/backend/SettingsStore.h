#pragma once
#include <QSettings>
#include <QString>

class SettingsStore {
 public:
  SettingsStore();
  QString definesText() const;
  QString paramsText() const;
  QString lastDir() const;
  void setDefinesText(const QString& v);
  void setParamsText(const QString& v);
  void setLastDir(const QString& v);

 private:
  QSettings s_;
};
