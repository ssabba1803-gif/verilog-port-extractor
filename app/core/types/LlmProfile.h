#pragma once
#include <string>
#include "../llm/UrlHost.h"

namespace vpe {
struct LlmProfile {
  std::string name;
  std::string baseUrl = "http://127.0.0.1:11434/v1";
  std::string model;
  bool needsApiKey = false;
  bool allowRemote = false;
  int timeoutSec = 300;

  // host가 정확히 localhost, 127.0.0.1, ::1일 때만 로컬이다.
  bool isRemote() const { return !isLocalHostUrl(baseUrl); }
};
}  // namespace vpe
