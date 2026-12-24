#include <cctype>
#include <optional>
#include <string>
#include "JsonParserClass.h"

namespace vpe {
namespace {
void appendUtf8(std::string& out, unsigned cp) {
  if (cp < 0x80) { out.push_back(static_cast<char>(cp)); return; }
  if (cp < 0x800) {
    out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
    out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    return;
  }
  out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
  out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
  out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
}
}  // namespace

std::optional<std::string> JsonParser::parseString() {
  if (pos_ >= t_.size() || t_[pos_] != '"') { return std::nullopt; }
  ++pos_;
  std::string out;
  while (pos_ < t_.size()) {
    char c = t_[pos_++];
    if (c == '"') { return out; }
    if (c != '\\') { out.push_back(c); continue; }
    if (!parseEscape(out)) { return std::nullopt; }
  }
  return std::nullopt;
}

bool JsonParser::parseEscape(std::string& out) {
  if (pos_ >= t_.size()) { return false; }
  char e = t_[pos_++];
  if (e == '"' || e == '\\' || e == '/') { out.push_back(e); return true; }
  if (e == 'b') { out.push_back('\b'); return true; }
  if (e == 'f') { out.push_back('\f'); return true; }
  if (e == 'n') { out.push_back('\n'); return true; }
  if (e == 'r') { out.push_back('\r'); return true; }
  if (e == 't') { out.push_back('\t'); return true; }
  if (e == 'u') { return parseHex4(out); }
  return false;
}

bool JsonParser::parseHex4(std::string& out) {
  if (pos_ + 4 > t_.size()) { return false; }
  unsigned cp = 0;
  for (size_t i = 0; i < 4; ++i) {
    char c = t_[pos_ + i];
    cp <<= 4;
    unsigned d = 0;
    if (c >= '0' && c <= '9') { d = static_cast<unsigned>(c - '0'); }
    else if (c >= 'a' && c <= 'f') { d = static_cast<unsigned>(c - 'a' + 10); }
    else if (c >= 'A' && c <= 'F') { d = static_cast<unsigned>(c - 'A' + 10); }
    else { return false; }
    cp |= d;
  }
  pos_ += 4;
  appendUtf8(out, cp);
  return true;
}

std::optional<double> JsonParser::parseNumber() {
  size_t start = pos_;
  if (pos_ < t_.size() && t_[pos_] == '-') { ++pos_; }
  while (pos_ < t_.size()) {
    char c = t_[pos_];
    bool part = std::isdigit(static_cast<unsigned char>(c)) || c == '.' ||
                c == 'e' || c == 'E' || c == '+' || c == '-';
    if (!part) { break; }
    ++pos_;
  }
  if (pos_ == start) { return std::nullopt; }
  try {
    return std::stod(t_.substr(start, pos_ - start));
  } catch (...) {
    return std::nullopt;
  }
}
}  // namespace vpe
