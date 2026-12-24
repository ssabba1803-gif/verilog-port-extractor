#pragma once
#include <string>
#include <vector>

namespace vpe {
std::string joinNumbers(const std::vector<long long>& v, const char* sep);
std::string describeWidth(const std::vector<long long>& dims,
                          const std::vector<long long>& arr);
}  // namespace vpe
