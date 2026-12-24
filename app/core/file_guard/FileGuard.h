#pragma once
#include <string>

namespace vpe {
bool moveReplace(const std::string& src, const std::string& dst,
                 std::string& error);
bool moveExclusive(const std::string& src, const std::string& dst,
                   std::string& error);
bool fileExists(const std::string& path);
bool removeFile(const std::string& path);
}  // namespace vpe
