#include "Cp949Codec.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace vpe {
namespace {
std::string asciiFallback(const std::string& bytes) {
  std::string out;
  out.reserve(bytes.size());
  for (char ch : bytes) {
    unsigned char c = static_cast<unsigned char>(ch);
    if (c < 0x80) { out.push_back(ch); continue; }
    out.push_back('?');
  }
  return out;
}
}  // namespace

#ifdef _WIN32
std::string cp949ToUtf8(const std::string& bytes) {
  if (bytes.empty()) { return {}; }
  int n = static_cast<int>(bytes.size());
  int wideLen = MultiByteToWideChar(949, 0, bytes.data(), n, nullptr, 0);
  if (wideLen <= 0) { return asciiFallback(bytes); }
  std::wstring wide(static_cast<size_t>(wideLen), L'\0');
  MultiByteToWideChar(949, 0, bytes.data(), n, wide.data(), wideLen);
  int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), wideLen,
                                    nullptr, 0, nullptr, nullptr);
  if (utf8Len <= 0) { return asciiFallback(bytes); }
  std::string out(static_cast<size_t>(utf8Len), '\0');
  WideCharToMultiByte(CP_UTF8, 0, wide.data(), wideLen, out.data(),
                      utf8Len, nullptr, nullptr);
  return out;
}
#else
std::string cp949ToUtf8(const std::string& bytes) {
  // Linux: CP949 변환은 선택 의존성(iconv)이 없으면 ASCII만 보존한다.
  return asciiFallback(bytes);
}
#endif
}  // namespace vpe
