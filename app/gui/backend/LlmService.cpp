#include "LlmService.h"
#include "../../core/llm/UrlHost.h"

LlmService::LlmService(QObject* parent) : QObject(parent) {}

LlmService::~LlmService() {
  cancel();
  QThread* t = thread_.data();
  thread_ = nullptr;
  if (t == nullptr) { return; }
  if (t->isRunning()) { t->wait(); }
  delete t;
}

void LlmService::cancel() {
  cancelled_.store(true);
  if (transport_) { transport_->cancel(); }
}

bool LlmService::isCancelled() const { return cancelled_.load(); }

void LlmService::onThreadFinished() {
  QThread* t = thread_.data();
  thread_ = nullptr;
  if (t != nullptr) { t->deleteLater(); }
}

void LlmService::start(const vpe::LlmProfile& profile, const QString& apiKey,
                       const std::vector<vpe::ModuleInfo>& modules,
                       const std::vector<std::string>& warnings,
                       int timeoutSec, int chunkLimit) {
  cancelled_.store(false);
  transport_ = std::make_shared<QtLlmTransport>();
  vpe::LlmProfile prof = profile;
  prof.timeoutSec = vpe::clampTimeoutSec(timeoutSec);
  std::string key = apiKey.toStdString();
  QThread* t = QThread::create([this, prof, key, modules, warnings,
                                chunkLimit] {
    runModules(prof, key, modules, warnings, chunkLimit);
  });
  thread_ = t;
  connect(t, &QThread::finished, this, &LlmService::onThreadFinished);
  t->start();
}
