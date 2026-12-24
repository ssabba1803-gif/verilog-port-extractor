#include "WidthDetail.h"
#include <string>
#include <vector>

namespace vpe {
namespace {
std::string withArrayPart(const std::string& head,
                          const std::vector<long long>& arr) {
  if (arr.empty()) { return head; }
  return head + ", 배열 " + joinNumbers(arr, "×");
}
}  // namespace

std::string joinNumbers(const std::vector<long long>& v, const char* sep) {
  std::string out;
  for (size_t i = 0; i < v.size(); ++i) {
    if (i > 0) { out += sep; }
    out += std::to_string(v[i]);
  }
  return out;
}

std::string describeWidth(const std::vector<long long>& dims,
                          const std::vector<long long>& arr) {
  if (dims.size() > 1) {
    return withArrayPart("차원 " + joinNumbers(dims, "×"), arr);
  }
  if (arr.empty()) { return "abs(msb-lsb)+1"; }
  if (dims.empty()) { return "배열 " + joinNumbers(arr, "×"); }
  return "원소 " + std::to_string(dims[0]) + ", 배열 " +
         joinNumbers(arr, "×");
}
}  // namespace vpe
