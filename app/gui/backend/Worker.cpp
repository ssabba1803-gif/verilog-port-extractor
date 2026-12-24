#include "Worker.h"
#include <utility>
#include "../../core/file_guard/TimeStamp.h"
#include "../../core/parser/SlangFrontend.h"

Worker::Worker(QString path, vpe::ExtractConfig config, QString tempBase,
               bool autoSaveClean, QObject* parent)
    : QThread(parent),
      path_(std::move(path)),
      config_(std::move(config)),
      tempBase_(std::move(tempBase)),
      autoSaveClean_(autoSaveClean) {}

void Worker::run() {
  vpe::SlangFrontend fe;
  auto progress = [this](int step, const std::string& state) {
    emit this->step(step, QString::fromStdString(state));
  };
  result = vpe::analyzeInputs(config_, fe, tempBase_.toStdString(),
                              progress);
  if (result.status == "error") {
    exitCode = 2;
    emit step(5, "skipped");
    emit step(6, "skipped");
    emit done();
    return;
  }
  bool needSave = autoSaveClean_ || result.status == "ok";
  if (!needSave) {
    exitCode = 1;
    emit step(5, "warning");
    emit done();
    return;
  }
  emit step(5, "progress");
  std::string err;
  bool ok = vpe::saveExtractOutputs(config_, result, vpe::nowStamp(), err);
  if (!ok) {
    errorText = QString::fromStdString(err);
    result.status = "error";
    exitCode = 2;
    emit step(5, "error");
    emit done();
    return;
  }
  saved = true;
  emit step(5, "done");
  exitCode = result.status == "warning" ? 1 : 0;
  emit done();
}
