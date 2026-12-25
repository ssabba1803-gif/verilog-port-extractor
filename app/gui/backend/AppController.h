#pragma once
#include <QList>
#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include "../../core/pipeline/ExtractPipeline.h"
#include "PreviewModel.h"
#include "SettingsStore.h"

class Worker;

class AppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QVariantList steps READ steps NOTIFY stepsChanged)
  Q_PROPERTY(QObject* portsModel READ portsModel CONSTANT)
 public:
  explicit AppController(QObject* parent = nullptr);
  ~AppController() override;
  QVariantMap ui() const;
  QVariantList steps() const { return steps_; }
  QObject* portsModel() const;

  Q_INVOKABLE void startPath(const QString& path);
  Q_INVOKABLE void chooseModule(const QString& name);
  Q_INVOKABLE void saveNow();
  Q_INVOKABLE void recompute();
  Q_INVOKABLE void reset();
  Q_INVOKABLE void showModule(int index);
  Q_INVOKABLE void searchPorts(const QString& text);
  Q_INVOKABLE void selectRows(const QVariantList& rows);
  Q_INVOKABLE void copyRows(bool includeHeader);
  Q_INVOKABLE void openPath(const QString& kind);
  Q_INVOKABLE void setOption(const QString& key, const QVariant& value);

 signals:
  void uiChanged();
  void stepsChanged();

 private slots:
  void onStep(int index, const QString& state);
  void onWorkerDone();

 private:
  vpe::ExtractConfig buildConfig(const QString& path) const;
  void startWorker(const QString& path, const vpe::ExtractConfig& cfg);
  void applyResult();
  void openModuleChoice();
  QString firstErrorMessage();
  void pushUi();
  void resetSteps();
  void appendLog(const QString& line);
  void setStep(int index, const QString& state);

  SettingsStore settings_;
  PreviewModel* preview_ = nullptr;
  Worker* worker_ = nullptr;
  vpe::ExtractResult result_;
  vpe::ExtractConfig config_;
  QString screen_ = "drop", statusText_, errorText_, warningText_;
  QString logText_, moduleLabel_, copyNote_;
  QString excelPath_, folderPath_, inputPath_;
  QString definesText_, paramsText_;
  QStringList candidates_, moduleNames_, logLines_;
  QList<int> selectedRows_;
  QVariantList steps_;
  bool busy_ = false, canSave_ = false, moduleChoiceOpen_ = false;
  int currentModule_ = 0, progressPercent_ = 0;
};
