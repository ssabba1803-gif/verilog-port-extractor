#include <QVariant>
#include "AppController.h"
#include "ConfigText.h"

void AppController::setOption(const QString& key, const QVariant& value) {
  if (key == "definesText") {
    definesText_ = value.toString();
    settings_.setDefinesText(definesText_);
  } else if (key == "paramsText") {
    paramsText_ = value.toString();
    settings_.setParamsText(paramsText_);
  }
  pushUi();
}
