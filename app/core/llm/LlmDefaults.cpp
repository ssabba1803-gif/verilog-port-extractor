#include "LlmDefaults.h"

namespace vpe {
LlmProfile companyProfile() {
  LlmProfile p;
  p.name = "회사 (Qwen)";
  p.baseUrl = "http://127.0.0.1:11434/v1";
  p.model = "qwen2.5-coder:32b";
  p.needsApiKey = false;
  p.allowRemote = false;
  p.timeoutSec = 300;
  return p;
}

LlmProfile homeProfile() {
  LlmProfile p;
  p.name = "집 (Claude)";
  p.baseUrl = "https://api.anthropic.com/v1";
  p.model = "claude-haiku-5-5";
  p.needsApiKey = true;
  p.allowRemote = true;
  p.timeoutSec = 300;
  return p;
}

std::vector<LlmProfile> defaultProfiles() {
  return {companyProfile(), homeProfile()};
}
}  // namespace vpe
