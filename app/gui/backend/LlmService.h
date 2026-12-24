#pragma once
#include <QObject>
#include <QPointer>
#include <QString>
#include <QThread>
#include <QVariantList>
#include <QVariantMap>
#include <atomic>
#include <memory>
#include <string>
#include <vector>
#include "../../core/types/LlmCheckResult.h"
#include "../../core/types/LlmProfile.h"
#include "../../core/types/ModuleInfo.h"
#include "QtLlmTransport.h"

vpe::LlmCheckResult llmResultFromMap(const QVariantMap& map);
QVariantMap llmResultToMap(const vpe::LlmCheckResult& r);

class LlmService : public QObject {
  Q_OBJECT
 public:
  explicit LlmService(QObject* parent = nullptr);
  ~LlmService() override;
  void start(const vpe::LlmProfile& profile, const QString& apiKey,
             const std::vector<vpe::ModuleInfo>& modules,
             const std::vector<std::string>& warnings,
             int timeoutSec, int chunkLimit);
  void cancel();
  bool isCancelled() const;

 signals:
  void moduleFinished(int index, const QVariantMap& result);
  void allFinished(const QVariantList& results);

 private:
  void runModules(vpe::LlmProfile prof, std::string key,
                  std::vector<vpe::ModuleInfo> modules,
                  std::vector<std::string> warnings, int chunkLimit);
  void onThreadFinished();
  QPointer<QThread> thread_;
  std::shared_ptr<QtLlmTransport> transport_;
  std::atomic<bool> cancelled_{false};
};
