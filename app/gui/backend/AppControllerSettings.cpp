#include <QFileInfo>
#include <QVariant>
#include "AppController.h"
#include "../../core/file_guard/TimeStamp.h"
#include "../../core/llm/CredentialStore.h"
#include "../../core/llm/LlmChecker.h"
#include "../../core/llm/LlmDefaults.h"
#include "../../core/llm/ProfileStore.h"
#include "AppPaths.h"
#include "ConfigText.h"
#include "QtLlmTransport.h"

namespace {
std::string profileKey(const QString& name) {
  return "profile:" + name.toStdString();
}
}  // namespace

void AppController::loadProfilesFromDisk() {
  profiles_ = vpe::loadProfiles(vpe::profilesFilePath());
  profileIndex_ = 0;
  QString saved = settings_.profileName();
  for (size_t i = 0; i < profiles_.size(); ++i) {
    if (QString::fromStdString(profiles_[i].name) == saved) {
      profileIndex_ = static_cast<int>(i);
    }
  }
  applyProfileFields();
}

void AppController::applyProfileFields() {
  if (profiles_.empty()) { return; }
  const vpe::LlmProfile& p = profiles_[profileIndex_];
  serverUrl_ = QString::fromStdString(p.baseUrl);
  modelName_ = QString::fromStdString(p.model);
  remoteProfile_ = p.allowRemote;
  timeoutSec_ = p.timeoutSec;
}

QVariantList AppController::profiles() const {
  QVariantList out;
  for (const vpe::LlmProfile& p : profiles_) {
    out << QString::fromStdString(p.name);
  }
  return out;
}

void AppController::setProfileIndex(int index) {
  if (index < 0 || index >= static_cast<int>(profiles_.size())) { return; }
  profileIndex_ = index;
  settings_.setProfileName(QString::fromStdString(profiles_[index].name));
  applyProfileFields();
  emit profilesChanged();
  pushUi();
}

QString AppController::apiKeyFor(int index) const {
  if (index < 0 || index >= static_cast<int>(profiles_.size())) { return ""; }
  std::string key;
  QString name = QString::fromStdString(profiles_[index].name);
  if (!vpe::loadSecret(profileKey(name), key)) { return ""; }
  return QString::fromStdString(key);
}
