#include "JsonWriter.h"
#include <cstdio>

namespace vpe {
std::string jsonEscape(const std::string& s) {
  std::string out;
  for (unsigned char c : s) {
    if (c == '"') { out += "\\\""; continue; }
    if (c == '\\') { out += "\\\\"; continue; }
    if (c == '\n') { out += "\\n"; continue; }
    if (c == '\r') { out += "\\r"; continue; }
    if (c == '\t') { out += "\\t"; continue; }
    if (c < 0x20) {
      char buf[8];
      std::snprintf(buf, sizeof(buf), "\\u%04x", c);
      out += buf;
      continue;
    }
    out.push_back(static_cast<char>(c));
  }
  return out;
}

std::string jsonQuote(const std::string& s) {
  return "\"" + jsonEscape(s) + "\"";
}
}  // namespace vpe
