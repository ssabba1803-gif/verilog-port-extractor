#include "QtLlmTransport.h"
#include <QEventLoop>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>
#include "../../core/llm/UrlHost.h"

namespace {
void applyHeadersSend(QNetworkRequest& req,
                      const std::vector<std::string>& headers) {
  for (const std::string& h : headers) {
    size_t pos = h.find(": ");
    if (pos == std::string::npos) { continue; }
    req.setRawHeader(QByteArray::fromStdString(h.substr(0, pos)),
                     QByteArray::fromStdString(h.substr(pos + 2)));
  }
}

// 오류 본문은 사용자 화면에 노출하지 않고 상태 코드만 요약한다.
QString formatHttpError(int status, const QString& netError) {
  if (status <= 0) {
    return netError.isEmpty() ? QString("HTTP 응답 없음") : netError;
  }
  return QString("HTTP 오류: %1").arg(status);
}

vpe::HttpResponse failureSend(const QString& msg) {
  vpe::HttpResponse r;
  r.ok = false;
  r.error = msg.toStdString();
  return r;
}
}  // namespace

vpe::HttpResponse QtLlmTransport::send(
    const QByteArray& verb, const QString& url, const QByteArray& body,
    const std::vector<std::string>& headers, int timeoutSec) {
  timeoutSec = vpe::clampTimeoutSec(timeoutSec);
  if (cancelled_.load()) { return failureSend("사용자 취소"); }
  QNetworkAccessManager mgr;
  QNetworkRequest req(QUrl(url));
  applyHeadersSend(req, headers);
  if (verb == "POST") {
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
  }
  QNetworkReply* reply = (verb == "GET") ? mgr.get(req) : mgr.post(req, body);
  QEventLoop loop;
  QTimer timer;
  QTimer poll;
  bool timedOut = false;
  timer.setSingleShot(true);
  QObject::connect(&timer, &QTimer::timeout, [&] {
    timedOut = true;
    reply->abort();
  });
  QObject::connect(&poll, &QTimer::timeout, [&] {
    if (cancelled_.load()) { reply->abort(); }
  });
  QObject::connect(reply, &QNetworkReply::finished, &loop,
                   &QEventLoop::quit);
  timer.start(timeoutSec * 1000);
  poll.start(150);
  loop.exec();
  timer.stop();
  poll.stop();
  vpe::HttpResponse res;
  res.httpStatus = reply->attribute(
      QNetworkRequest::HttpStatusCodeAttribute).toInt();
  res.body = reply->readAll().toStdString();
  const bool statusOk = res.httpStatus >= 200 && res.httpStatus < 300;
  if (cancelled_.load()) {
    reply->deleteLater();
    return failureSend("사용자 취소");
  }
  if (timedOut) {
    reply->deleteLater();
    return failureSend(QString("시간 초과 (%1초)").arg(timeoutSec));
  }
  if (!statusOk || reply->error() != QNetworkReply::NoError) {
    QString msg = formatHttpError(res.httpStatus, reply->errorString());
    reply->deleteLater();
    return failureSend(msg);
  }
  res.ok = true;
  reply->deleteLater();
  return res;
}
