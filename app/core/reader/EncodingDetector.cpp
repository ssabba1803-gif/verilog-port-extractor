#include "EncodingDetector.h"

namespace vpe {
namespace {
bool isCont(unsigned char c) { return (c & 0xC0) == 0x80; }

bool tailOk(const std::string& s, size_t i, int extra) {
  if (i + static_cast<size_t>(extra) >= s.size()) { return false; }
  for (int k = 1; k <= extra; ++k) {
    unsigned char c = static_cast<unsigned char>(s[i + k]);
    if (!isCont(c)) { return false; }
  }
  return true;
}

// 과장 인코딩·서로게이트·U+10FFFF 초과 리터럴을 해석하지 않는다.
bool secondByteOk(unsigned char lead, unsigned char second) {
  if (lead == 0xE0) { return second >= 0xA0 && second <= 0xBF; }
  if (lead == 0xED) { return second >= 0x80 && second <= 0x9F; }
  if (lead == 0xF0) { return second >= 0x90 && second <= 0xBF; }
  if (lead == 0xF4) { return second >= 0x80 && second <= 0x8F; }
  return true;
}

bool isCp949Trail(unsigned char c) {
  if (c >= 0x41 && c <= 0x5A) { return true; }
  if (c >= 0x61 && c <= 0x7A) { return true; }
  return c >= 0x81 && c <= 0xFE;
}
}  // namespace

int utf8ExtraBytes(unsigned char c) {
  if (c >= 0xC2 && c <= 0xDF) { return 1; }
  if (c >= 0xE0 && c <= 0xEF) { return 2; }
  if (c >= 0xF0 && c <= 0xF4) { return 3; }
  return 0;
}

bool isValidUtf8(const std::string& s) {
  size_t i = 0;
  while (i < s.size()) {
    unsigned char c = static_cast<unsigned char>(s[i]);
    if (c < 0x80) { ++i; continue; }
    int extra = utf8ExtraBytes(c);
    if (extra == 0) { return false; }
    if (!tailOk(s, i, extra)) { return false; }
    unsigned char second = static_cast<unsigned char>(s[i + 1]);
    if (!secondByteOk(c, second)) { return false; }
    i += static_cast<size_t>(extra) + 1;
  }
  return true;
}

bool looksLikeCp949(const std::string& s) {
  size_t i = 0;
  while (i < s.size()) {
    unsigned char c = static_cast<unsigned char>(s[i]);
    if (c < 0x80) { ++i; continue; }
    if (c < 0x81 || c > 0xFE) { return false; }
    if (i + 1 >= s.size()) { return false; }
    unsigned char t = static_cast<unsigned char>(s[i + 1]);
    if (!isCp949Trail(t)) { return false; }
    i += 2;
  }
  return true;
}

std::string stripUtf8Bom(const std::string& bytes) {
  if (bytes.size() < 3) { return bytes; }
  unsigned char a = static_cast<unsigned char>(bytes[0]);
  unsigned char b = static_cast<unsigned char>(bytes[1]);
  unsigned char c = static_cast<unsigned char>(bytes[2]);
  if (a == 0xEF && b == 0xBB && c == 0xBF) { return bytes.substr(3); }
  return bytes;
}

EncodingKind detectEncoding(const std::string& bytes) {
  if (bytes.size() >= 3 &&
      static_cast<unsigned char>(bytes[0]) == 0xEF &&
      static_cast<unsigned char>(bytes[1]) == 0xBB &&
      static_cast<unsigned char>(bytes[2]) == 0xBF) {
    return EncodingKind::Utf8Bom;
  }
  if (isValidUtf8(bytes)) { return EncodingKind::Utf8; }
  if (looksLikeCp949(bytes)) { return EncodingKind::Cp949; }
  return EncodingKind::Unknown;
}
}  // namespace vpe
