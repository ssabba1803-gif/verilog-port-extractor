#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include "../parser/ModuleFinder.h"
#include "../parser/SourceSanitizer.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
namespace {
std::string lowerText(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}

bool isSyntaxClass(const Diagnostic& d) {
  const std::string hay = lowerText(d.code + " " + d.message);
  static const char* words[] = {"syntax", "expected", "unexpected",
      "parse", "token", "invalid token", "missing '", "invalid number"};
  for (const char* w : words) {
    if (hay.find(w) != std::string::npos) { return true; }
  }
  return false;
}

bool isWidthOrIdentIssue(const Diagnostic& d) {
  const std::string hay = lowerText(d.code + " " + d.message);
  static const char* words[] = {"undeclared", "identifier", "parameter",
      "width", "range", "dimension"};
  for (const char* w : words) {
    if (hay.find(w) != std::string::npos) { return true; }
  }
  return false;
}

bool inList(const std::vector<std::string>& names,
            const std::string& name) {
  return std::find(names.begin(), names.end(), name) != names.end();
}
}  // namespace

void filterSubmoduleDiagnostics(const PreparedInputs& prep,
                                const std::vector<std::string>& keepModules,
                                ExtractResult& res) {
  if (keepModules.empty() || prep.sources.empty()) { return; }
  const std::string clean = sanitizeSource(prep.sources[0].text);
  const std::vector<ModuleRange> ranges = findModuleRanges(clean);
  for (Diagnostic& d : res.diagnostics) {
    if (d.severity != Severity::Error || d.stage != "파싱") { continue; }
    if (d.line <= 0) { continue; }
    std::string owner;
    for (const ModuleRange& r : ranges) {
      if (d.line >= r.startLine && d.line <= r.endLine) {
        owner = r.name;
        break;
      }
    }
    if (owner.empty() || inList(keepModules, owner)) { continue; }
    // 구문 오류·계층 오류(중복/순환 등)는 그대로 실패시킨다.
    if (isSyntaxClass(d)) { continue; }
    if (!isWidthOrIdentIssue(d)) { continue; }
    // 하위 모듈의 폭 미확정(미선언 식별자 등) 진단만 경고로 낮춘다.
    d.severity = Severity::Warning;
    d.fixHint = "하위 모듈 " + owner + " 진단(최상위 추출에는 영향 없음)";
  }
}
}  // namespace pipeline
}  // namespace vpe
