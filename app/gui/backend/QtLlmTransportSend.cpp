#include "QtLlmTransport.h"
#include <QEventLoop>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>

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

QString formatHttpError(int status, const QString& errorString) {
  if (status <= 0) { return errorString; }
  return QString("HTTP %1: %2").arg(status).arg(errorString);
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
  cancelled_.store(false);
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
  if (cancelled_.load()) {
    reply->deleteLater();
    return failureSend("사용자 취소");
  }
  if (timedOut) {
    reply->deleteLater();
    return failureSend(QString("시간 초과 (%1초)").arg(timeoutSec));
  }
  if (reply->error() != QNetworkReply::NoError) {
    QString msg = formatHttpError(res.httpStatus, reply->errorString());
    reply->deleteLater();
    return failureSend(msg);
  }
  res.ok = true;
  reply->deleteLater();
  return res;
}
