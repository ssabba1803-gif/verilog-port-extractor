#include "Worker.h"
#include <utility>
#include "../../core/parser/SlangFrontend.h"

Worker::Worker(QString path, vpe::ExtractConfig config, QString tempBase,
               QObject* parent)
    : QThread(parent),
      path_(std::move(path)),
      config_(std::move(config)),
      tempBase_(std::move(tempBase)) {}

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
  exitCode = result.status == "warning" ? 1 : 0;
  emit done();
}
