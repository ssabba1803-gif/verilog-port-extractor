#include "AppPaths.h"
#include <QDir>
#include <QStandardPaths>

namespace vpe {
std::string appConfigDir() {
  QString dir = QStandardPaths::writableLocation(
      QStandardPaths::AppConfigLocation);
  QDir().mkpath(dir);
  return dir.toStdString();
}

std::string profilesFilePath() {
  return appConfigDir() + "/profiles.json";
}

std::string tempBaseDir() {
  QString base = QDir::tempPath() + "/verilog-port-extractor";
  QDir().mkpath(base);
  return base.toStdString();
}
}  // namespace vpe
