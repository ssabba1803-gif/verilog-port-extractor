#include "UrlHost.h"
#include <algorithm>
#include <cctype>

namespace vpe {
namespace {
std::string lowerText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool validHostChar(char c) {
  unsigned char u = static_cast<unsigned char>(c);
  return std::isalnum(u) || c == '.' || c == '-' || c == '_';
}

bool validHost(const std::string& host) {
  if (host.empty()) { return false; }
  for (char c : host) {
    if (!validHostChar(c)) { return false; }
  }
  return true;
}

std::string bracketHost(const std::string& hp) {
  size_t close = hp.find(']');
  if (close == std::string::npos) { return ""; }
  if (close + 1 < hp.size() && hp[close + 1] != ':') { return ""; }
  std::string inner = lowerText(hp.substr(1, close - 1));
  for (char c : inner) {
    bool ok = std::isxdigit(static_cast<unsigned char>(c)) || c == ':' ||
              c == '.';
    if (!ok) { return ""; }
  }
  return inner;
}

std::string hostFromAuthority(const std::string& authority) {
  size_t at = authority.rfind('@');
  std::string hp =
      (at == std::string::npos) ? authority : authority.substr(at + 1);
  if (hp.empty()) { return ""; }
  if (hp[0] == '[') { return bracketHost(hp); }
  size_t colon = hp.find(':');
  std::string host =
      lowerText((colon == std::string::npos) ? hp : hp.substr(0, colon));
  if (!validHost(host)) { return ""; }
  return host;
}
}  // namespace

std::string urlHost(const std::string& url) {
  size_t sep = url.find("://");
  if (sep == std::string::npos) { return ""; }
  std::string scheme = lowerText(url.substr(0, sep));
  if (scheme != "http" && scheme != "https") { return ""; }
  size_t start = sep + 3;
  size_t end = url.find_first_of("/?#", start);
  std::string authority = url.substr(start, end - start);
  return hostFromAuthority(authority);
}

bool isLocalHostUrl(const std::string& url) {
  std::string host = urlHost(url);
  if (host.empty()) { return false; }
  return host == "localhost" || host == "127.0.0.1" || host == "::1";
}

int clampTimeoutSec(int sec) { return std::clamp(sec, 1, 3600); }
}  // namespace vpe
