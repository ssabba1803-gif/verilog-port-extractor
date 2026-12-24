#pragma once
#include <QList>
#include <QObject>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <vector>
#include "../../core/pipeline/ExtractPipeline.h"
#include "../../core/types/LlmProfile.h"
#include "PreviewModel.h"
#include "SettingsStore.h"

class Worker;
class LlmService;

class AppController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QVariantMap ui READ ui NOTIFY uiChanged)
  Q_PROPERTY(QVariantList steps READ steps NOTIFY stepsChanged)
  Q_PROPERTY(QVariantList profiles READ profiles NOTIFY profilesChanged)
  Q_PROPERTY(QObject* portsModel READ portsModel CONSTANT)
 public:
  explicit AppController(QObject* parent = nullptr);
  ~AppController() override;
  QVariantMap ui() const;
  QVariantList steps() const { return steps_; }
  QVariantList profiles() const;
  QObject* portsModel() const;

  Q_INVOKABLE void startPath(const QString& path);
  Q_INVOKABLE void chooseModule(const QString& name);
  Q_INVOKABLE void saveNow(); Q_INVOKABLE void recompute();
  Q_INVOKABLE void reset(); Q_INVOKABLE void showModule(int index);
  Q_INVOKABLE void searchPorts(const QString& text);
  Q_INVOKABLE void selectRows(const QVariantList& rows);
  Q_INVOKABLE void copyRows(bool includeHeader);
  Q_INVOKABLE void openPath(const QString& kind);
  Q_INVOKABLE void cancelLlm();
  Q_INVOKABLE void setOption(const QString& key, const QVariant& value);
  Q_INVOKABLE void setProfileIndex(int index);
  Q_INVOKABLE void saveProfile(const QString& apiKey, bool confirmed);
  Q_INVOKABLE void testConnection(const QString& apiKey);

 signals:
  void uiChanged();
  void stepsChanged();
  void profilesChanged();

 private slots:
  void onStep(int index, const QString& state);
  void onWorkerDone();
  void onLlmModule(int index, const QVariantMap& map);
  void onLlmAll(const QVariantList& list);

 private:
  vpe::ExtractConfig buildConfig(const QString& path) const;
  void startWorker(const QString& path, const vpe::ExtractConfig& cfg);
  void startLlm();
  void applyResult();
  void refreshLlmBadge(); void openModuleChoice();
  void markLlmSkipped(const QString& status);
  void applyLlmToggle(bool on);
  void stopLlmByUser();
  QString firstErrorMessage();
  void loadProfilesFromDisk(); void applyProfileFields();
  void pushUi(); void resetSteps();
  void appendLog(const QString& line);
  void setStep(int index, const QString& state);
  QString apiKeyFor(int index) const;

  SettingsStore settings_;
  PreviewModel* preview_ = nullptr;
  Worker* worker_ = nullptr;
  LlmService* llm_ = nullptr;
  vpe::ExtractResult result_;
  vpe::ExtractConfig config_;
  std::vector<vpe::LlmProfile> profiles_;
  QString screen_ = "drop", statusText_, errorText_, warningText_;
  QString llmStatus_, llmBadge_, llmBadgeKind_, llmSummary_;
  QString connectionStatus_, logText_, moduleLabel_;
  QString excelPath_, folderPath_, serverUrl_, modelName_, inputPath_;
  QString includeDirs_, definesText_, paramsText_;
  QStringList candidates_, moduleNames_, logLines_;
  QList<int> selectedRows_;
  QVariantList steps_;
  bool busy_ = false, canSave_ = false, moduleChoiceOpen_ = false;
  bool remoteProfile_ = false, llmCancelable_ = false, llmToggle_ = true;
  int currentModule_ = 0, profileIndex_ = 0;
  int progressPercent_ = 0, timeoutSec_ = 300;
};
