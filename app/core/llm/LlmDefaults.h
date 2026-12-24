#pragma once
#include <vector>
#include "../types/LlmProfile.h"

namespace vpe {
std::vector<LlmProfile> defaultProfiles();
LlmProfile companyProfile();
LlmProfile homeProfile();
}  // namespace vpe
