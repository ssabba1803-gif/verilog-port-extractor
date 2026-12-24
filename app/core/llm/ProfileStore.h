#pragma once
#include <string>
#include <vector>
#include "../types/LlmProfile.h"

namespace vpe {
std::vector<LlmProfile> loadProfiles(const std::string& path);
bool saveProfiles(const std::string& path,
                  const std::vector<LlmProfile>& profiles);
}  // namespace vpe
