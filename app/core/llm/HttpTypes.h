#pragma once
#include <string>

namespace vpe {
struct HttpResponse {
  bool ok = false;
  int httpStatus = 0;
  std::string body;
  std::string error;
};
}  // namespace vpe
