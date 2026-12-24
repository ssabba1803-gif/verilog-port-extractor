#include "QtLlmTransport.h"
#include <QEventLoop>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QUrl>


vpe::HttpResponse QtLlmTransport::postJson(
    const std::string& url, const std::string& body,
    const std::vector<std::string>& headers, int timeoutSec) {
  return send("POST", QString::fromStdString(url),
              QByteArray::fromStdString(body), headers, timeoutSec);
}

vpe::HttpResponse QtLlmTransport::get(
    const std::string& url, const std::vector<std::string>& headers,
    int timeoutSec) {
  return send("GET", QString::fromStdString(url), QByteArray(), headers,
              timeoutSec);
}

void QtLlmTransport::cancel() { cancelled_.store(true); }
