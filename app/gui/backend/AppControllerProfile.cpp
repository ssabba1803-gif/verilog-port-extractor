#include <QVariant>
#include "AppController.h"
#include "../../core/llm/CredentialStore.h"
#include "../../core/llm/LlmChecker.h"
#include "../../core/llm/ProfileStore.h"
#include "AppPaths.h"
#include "QtLlmTransport.h"

namespace {
std::string profileKey(const QString& name) {
  return "profile:" + name.toStdString();
}
}  // namespace

void AppController::saveProfile(const QString& apiKey, bool confirmed) {
  if (profiles_.empty()) { return; }
  vpe::LlmProfile& p = profiles_[profileIndex_];
  p.baseUrl = serverUrl_.toStdString();
  p.model = modelName_.toStdString();
  p.timeoutSec = vpe::clampTimeoutSec(timeoutSec_);
#ifdef VPE_COMPANY_PC
  if (p.isRemote() || p.allowRemote) {
    connectionStatus_ = "회사 PC에서는 원격 LLM 프로필을 저장할 수 없습니다";
    pushUi();
    return;
  }
#endif
  if (p.isRemote() && !confirmed) {
    connectionStatus_ =
        "원격 서버 전송 확인이 필요합니다: "
        "포트 선언이 이 서버로 전송됩니다";
    pushUi();
    return;
  }
  if (!apiKey.isEmpty()) {
    vpe::saveSecret(profileKey(QString::fromStdString(p.name)),
                    apiKey.toStdString());
    p.needsApiKey = true;
  }
  bool ok = vpe::saveProfiles(vpe::profilesFilePath(), profiles_);
  connectionStatus_ = ok ? "프로필 저장됨" : "프로필 저장 실패";
  settings_.setProfileName(QString::fromStdString(p.name));
  pushUi();
}

void AppController::testConnection(const QString& apiKey) {
  if (profiles_.empty()) { return; }
  vpe::LlmProfile p = profiles_[profileIndex_];
  p.baseUrl = serverUrl_.toStdString();
  p.model = modelName_.toStdString();
  p.timeoutSec = 8;
#ifdef VPE_COMPANY_PC
  if (p.isRemote() || p.allowRemote) {
    connectionStatus_ = "회사 PC에서는 원격 LLM 서버에 연결할 수 없습니다";
    pushUi();
    return;
  }
#endif
  QtLlmTransport transport;
  std::string key = apiKey.isEmpty()
      ? apiKeyFor(profileIndex_).toStdString() : apiKey.toStdString();
  vpe::HttpResponse resp = vpe::testProfileConnection(transport, p, key);
  if (!resp.ok) {
    connectionStatus_ = "연결 실패: " + QString::fromStdString(resp.error);
    pushUi();
    return;
  }
  std::vector<std::string> models = vpe::parseModelList(resp.body);
  QString text = QString("연결 성공: 모델 %1개").arg(models.size());
  if (models.empty()) { connectionStatus_ = text; pushUi(); return; }
  text += " (" + QString::fromStdString(models[0]) + ")";
  connectionStatus_ = text;
  pushUi();
}
