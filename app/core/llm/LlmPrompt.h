#pragma once
#include <map>
#include <string>
#include <vector>
#include "../types/LlmProfile.h"
#include "../types/PortInfo.h"

namespace vpe {
struct LlmPromptInput {
  std::string moduleName;
  std::vector<PortInfo> ports;
  std::map<std::string, long long> params;
  std::vector<std::string> warnings;
  bool partial = false;
};

std::string buildChatRequestBody(const LlmProfile& profile,
                                 const LlmPromptInput& input);
}  // namespace vpe
