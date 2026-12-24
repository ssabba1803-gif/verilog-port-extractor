#pragma once
#include <string>
#include <vector>
#include "HttpTypes.h"

namespace vpe {
class LlmTransport {
 public:
  virtual ~LlmTransport() = default;
  virtual HttpResponse postJson(const std::string& url,
                                 const std::string& body,
                                 const std::vector<std::string>& headers,
                                 int timeoutSec) = 0;
  virtual HttpResponse get(const std::string& url,
                           const std::vector<std::string>& headers,
                           int timeoutSec) = 0;
  virtual void cancel() {}
};
}  // namespace vpe
