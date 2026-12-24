#pragma once
#include <string>

namespace vpe {
bool saveSecret(const std::string& key, const std::string& value);
bool loadSecret(const std::string& key, std::string& value);
bool deleteSecret(const std::string& key);
}  // namespace vpe
