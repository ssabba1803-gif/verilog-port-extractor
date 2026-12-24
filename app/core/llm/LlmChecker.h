#pragma once
#include <string>
#include <vector>
#include "../types/LlmProfile.h"
#include "HttpTypes.h"
#include "LlmPrompt.h"
#include "LlmTransport.h"

namespace vpe {
std::vector<std::string> authHeaders(const LlmProfile& profile,
                                     const std::string& apiKey);
LlmCheckResult runLlmCheck(LlmTransport& transport,
                           const LlmProfile& profile,
                           const std::string& apiKey,
                           const LlmPromptInput& input,
                           size_t maxChars);
HttpResponse testProfileConnection(LlmTransport& transport,
                                   const LlmProfile& profile,
                                   const std::string& apiKey);
std::vector<std::string> parseModelList(const std::string& body);
}  // namespace vpe
