#pragma once
#include <QObject>
#include <QThread>
#include <QVariantList>
#include <QVariantMap>
#include <memory>
#include "../../core/types/LlmCheckResult.h"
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

 signals:
  void moduleFinished(int index, const QVariantMap& result);
  void allFinished(const QVariantList& results);

 private:
  QThread* thread_ = nullptr;
  std::shared_ptr<QtLlmTransport> transport_;
};
