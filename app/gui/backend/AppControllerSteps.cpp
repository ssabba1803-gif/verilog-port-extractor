#include "AppController.h"

void AppController::resetSteps() {
  steps_.clear();
  const char* names[7] = {"파일 읽기·인코딩", "slang 파싱",
      "최상위 모듈 선택", "포트·폭 추출", "구조 검증",
      "Excel·보고서 저장", "LLM 점검"};
  for (int i = 0; i < 7; ++i) {
    QVariantMap s;
    s["name"] = QString::fromUtf8(names[i]);
    s["state"] = "waiting";
    steps_.append(s);
  }
  progressPercent_ = 0;
}

void AppController::setStep(int index, const QString& state) {
  if (index < 0 || index >= steps_.size()) { return; }
  QVariantMap s = steps_[index].toMap();
  s["state"] = state;
  steps_[index] = s;
  int done = 0;
  for (const QVariant& v : steps_) {
    QString st = v.toMap().value("state").toString();
    if (st == "done" || st == "warning" || st == "skipped") { ++done; }
  }
  progressPercent_ = (done * 100) / steps_.size();
}
