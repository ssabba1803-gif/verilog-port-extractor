#include "AppController.h"
#include <QFileInfo>
#include <QUrl>
#include "LlmService.h"
#include "Worker.h"

namespace {
QString fromStd(const std::string& s) {
  return QString::fromStdString(s);
}
}  // namespace

void AppController::startPath(const QString& path) {
  if (busy_) { return; }
  QString local = path;
  if (local.startsWith("file://")) { local = QUrl(local).toLocalFile(); }
  if (!QFileInfo::exists(local)) {
    errorText_ = "파일을 찾을 수 없음: " + local;
    appendLog(errorText_);
    pushUi();
    return;
  }
  inputPath_ = local;
  settings_.setLastDir(QFileInfo(local).absolutePath());
  config_ = buildConfig(local);
  resetSteps();
  screen_ = "progress";
  errorText_.clear();
  warningText_.clear();
  llmStatus_.clear();
  excelPath_.clear();
  folderPath_.clear();
  canSave_ = false;
  appendLog("분석 시작: " + local);
  startWorker(local, config_, false);
}

void AppController::startWorker(const QString& path,
                                const vpe::ExtractConfig& cfg,
                                bool autoSaveClean) {
  busy_ = true;
  worker_ = new Worker(path, cfg, fromStd(vpe::tempBaseDir()),
                       autoSaveClean, this);
  connect(worker_, &Worker::step, this, &AppController::onStep);
  connect(worker_, &QThread::finished, this, &AppController::onWorkerDone);
  worker_->start();
  pushUi();
  emit stepsChanged();
}

void AppController::onStep(int index, const QString& state) {
  setStep(index, state);
  appendLog(QString("[%1] %2").arg(index + 1).arg(state));
  pushUi();
  emit stepsChanged();
}

void AppController::onWorkerDone() {
  busy_ = false;
  result_ = worker_->result;
  bool saved = worker_->saved;
  if (!worker_->errorText.isEmpty()) { errorText_ = worker_->errorText; }
  worker_->deleteLater();
  worker_ = nullptr;
  if (result_.needsModuleChoice) {
    moduleChoiceOpen_ = true;
    candidates_.clear();
    for (const std::string& c : result_.candidateModules) {
      candidates_ << fromStd(c);
    }
    pushUi();
    return;
  }
  if (result_.status == "error") {
    screen_ = "result";
    errorText_ = errorText_.isEmpty() ? firstErrorMessage() : errorText_;
    statusText_ = "오류";
    pushUi();
    return;
  }
  applyResult();
  canSave_ = !saved;
  screen_ = "result";
  pushUi();
  if (saved) { startLlm(); return; }
  llmStatus_ = "저장을 누른 뒤 LLM 점검을 실행합니다";
  pushUi();
}
