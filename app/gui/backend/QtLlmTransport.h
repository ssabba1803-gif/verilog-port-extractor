#pragma once
#include <QNetworkAccessManager>
#include <QByteArray>
#include <QString>
#include <atomic>
#include "../../core/llm/LlmTransport.h"

class QtLlmTransport : public vpe::LlmTransport {
 public:
  vpe::HttpResponse postJson(const std::string& url,
                             const std::string& body,
                             const std::vector<std::string>& headers,
                             int timeoutSec) override;
  vpe::HttpResponse get(const std::string& url,
                        const std::vector<std::string>& headers,
                        int timeoutSec) override;
  void cancel() override;

 private:
  vpe::HttpResponse send(const QByteArray& verb, const QString& url,
                         const QByteArray& body,
                         const std::vector<std::string>& headers,
                         int timeoutSec);
  std::atomic<bool> cancelled_{false};
};
