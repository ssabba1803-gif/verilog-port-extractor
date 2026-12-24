#pragma once
#include <string>

namespace vpe {
// RFC 3986 authority에서 host만 소문자로 추출한다. 실패 시 빈 문자열.
std::string urlHost(const std::string& url);
bool isLocalHostUrl(const std::string& url);
int clampTimeoutSec(int sec);
}  // namespace vpe
