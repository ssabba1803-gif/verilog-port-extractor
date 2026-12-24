#pragma once
#include <string>
#include "../types/LlmCheckResult.h"
#include "HttpTypes.h"

namespace vpe {
std::string extractMessageContent(const std::string& body);
LlmCheckResult parseLlmResponse(const HttpResponse& resp,
                                const std::string& moduleName,
                                const std::string& model);
}  // namespace vpe
