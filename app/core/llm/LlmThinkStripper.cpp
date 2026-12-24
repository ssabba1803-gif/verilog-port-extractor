#include "LlmThinkStripper.h"

namespace vpe {
namespace {
std::string removeBlock(const std::string& s, const std::string& open,
                        const std::string& close) {
  std::string out;
  size_t i = 0;
  while (i < s.size()) {
    size_t a = s.find(open, i);
    if (a == std::string::npos) { out += s.substr(i); break; }
    out += s.substr(i, a - i);
    size_t b = s.find(close, a + open.size());
    if (b == std::string::npos) { break; }
    i = b + close.size();
  }
  return out;
}

size_t matchBrace(const std::string& s, size_t start) {
  int depth = 0;
  bool inStr = false;
  bool esc = false;
  for (size_t i = start; i < s.size(); ++i) {
    char c = s[i];
    if (inStr && esc) { esc = false; continue; }
    if (inStr && c == '\\') { esc = true; continue; }
    if (c == '"') { inStr = !inStr; continue; }
    if (inStr) { continue; }
    if (c == '{') { ++depth; continue; }
    if (c != '}') { continue; }
    --depth;
    if (depth == 0) { return i; }
  }
  return std::string::npos;
}
}  // namespace

std::string stripThinking(const std::string& text) {
  const std::string openTag = "<" "think" ">";
  const std::string closeTag = "<" "/think" ">";
  // 코드 펜스(```json ... ```)는 내용을 지우지 않는다.
  // 생각 태그만 제거하고 extractJsonObject가 펜스 안의 JSON을 뽑는다.
  std::string s = removeBlock(text, openTag, closeTag);
  size_t endThink = s.rfind(closeTag);
  if (endThink != std::string::npos) {
    return s.substr(endThink + closeTag.size());
  }
  return s;
}

std::string extractJsonObject(const std::string& text) {
  // 생각 과정이 섞여 와도 첫 '{'부터 균형 잡힌 객체만 뽑는다.
  size_t start = text.find('{');
  if (start == std::string::npos) { return ""; }
  size_t end = matchBrace(text, start);
  if (end == std::string::npos) { return ""; }
  return text.substr(start, end - start + 1);
}
}  // namespace vpe
