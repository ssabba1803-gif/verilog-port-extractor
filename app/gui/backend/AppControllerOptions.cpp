#include <QVariant>
#include "../../core/llm/UrlHost.h"
#include "AppController.h"
#include "ConfigText.h"

void AppController::setOption(const QString& key, const QVariant& value) {
  if (key == "includeDirs") {
    includeDirs_ = value.toString();
    QStringList dirs;
    for (const std::string& d : vpe::splitItemLines(includeDirs_)) {
      dirs << QString::fromStdString(d);
    }
    settings_.setIncludeDirs(dirs);
  } else if (key == "definesText") {
    definesText_ = value.toString();
    settings_.setDefinesText(definesText_);
  } else if (key == "paramsText") {
    paramsText_ = value.toString();
    settings_.setParamsText(paramsText_);
  } else if (key == "serverUrl") {
    serverUrl_ = value.toString();
    if (!profiles_.empty()) { profiles_[profileIndex_].baseUrl =
        serverUrl_.toStdString(); }
  } else if (key == "modelName") {
    modelName_ = value.toString();
    if (!profiles_.empty()) { profiles_[profileIndex_].model =
        modelName_.toStdString(); }
  } else if (key == "llmEnabled") {
    applyLlmToggle(value.toBool());
    return;
  } else if (key == "timeoutSec") {
    timeoutSec_ = vpe::clampTimeoutSec(value.toInt());
    settings_.setLlmTimeoutSec(timeoutSec_);
    if (profiles_.empty()) { pushUi(); return; }
    profiles_[profileIndex_].timeoutSec = timeoutSec_;
  }
  pushUi();
}
