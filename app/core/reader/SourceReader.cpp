#include "SourceReader.h"
#include <fstream>
#include <sstream>
#include "Cp949Codec.h"
#include "EncodingDetector.h"
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace {
std::string normalizeNewlines(const std::string& in) {
  std::string out;
  out.reserve(in.size());
  for (size_t i = 0; i < in.size(); ++i) {
    char ch = in[i];
    if (ch == '\r' && i + 1 < in.size() && in[i + 1] == '\n') { ++i; }
    if (ch == '\r') { out.push_back('\n'); continue; }
    out.push_back(ch);
  }
  return out;
}
}  // namespace

SourceText readSourceText(const std::string& path) {
  SourceText out;
  out.path = path;
  std::ifstream in(pathFromUtf8(path), std::ios::binary);
  if (!in) {
    out.error = "파일을 열 수 없음: " + path;
    return out;
  }
  std::ostringstream ss;
  ss << in.rdbuf();
  std::string bytes = ss.str();
  EncodingKind kind = detectEncoding(bytes);
  out.encoding = kind;
  if (kind == EncodingKind::Unknown) {
    out.error = "인코딩 판별 실패(UTF-8/CP949 아님): " + path;
    return out;
  }
  if (kind == EncodingKind::Cp949) {
    out.text = normalizeNewlines(cp949ToUtf8(bytes));
  } else {
    out.text = normalizeNewlines(stripUtf8Bom(bytes));
  }
  out.ok = true;
  return out;
}
}  // namespace vpe
