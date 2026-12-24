#pragma once
#include <string>

namespace vpe {
struct LlmProfile {
  std::string name;
  std::string baseUrl = "http://127.0.0.1:11434/v1";
  std::string model;
  bool needsApiKey = false;
  bool allowRemote = false;
  int timeoutSec = 300;

  bool isRemote() const {
    return baseUrl.rfind("http://127.0.0.1", 0) != 0 &&
           baseUrl.rfind("http://localhost", 0) != 0;
  }
};
}  // namespace vpe
