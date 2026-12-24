#include "StructureValidator.h"
#include "DiagnosticMapper.h"

namespace vpe {
namespace {
bool isBlank(const std::string& s) {
  for (char c : s) {
    if (c != ' ' && c != '\t' && c != '\n' && c != '\r') { return false; }
  }
  return true;
}

Diagnostic portDiag(const PortInfo& p, Severity sev,
                    const std::string& msg, const std::string& hint) {
  return makeDiag(sev, "검증", p.sourceFile, p.sourceLine, 0, msg, hint);
}

// 같은 이름의 중복 포트는 첫 번째 포트에서 한 번만 보고한다.
void checkDuplicate(const ModuleInfo& m, size_t index,
                    std::vector<Diagnostic>& out) {
  const PortInfo& p = m.ports[index];
  for (size_t k = 0; k < index; ++k) {
    if (m.ports[k].name == p.name) { return; }
  }
  size_t count = 0;
  for (const PortInfo& q : m.ports) {
    if (q.name == p.name) { ++count; }
  }
  if (count < 2) { return; }
  out.push_back(portDiag(p, Severity::Error,
      "중복 포트: " + p.name, "같은 이름의 포트 선언을 하나로 정리하세요"));
}
}  // namespace

void validateSourceText(const std::string& file, const std::string& text,
                        std::vector<Diagnostic>& diags) {
  if (!isBlank(text)) { return; }
  diags.push_back(makeDiag(Severity::Error, "검증", file, 0, 0,
      "빈 파일입니다", "내용이 있는 소스 파일을 선택하세요"));
}

std::vector<Diagnostic> validateModules(
    const std::vector<ModuleInfo>& modules) {
  std::vector<Diagnostic> out;
  for (const ModuleInfo& m : modules) {
    if (m.ports.empty()) {
      out.push_back(makeDiag(Severity::Warning, "검증", m.sourceFile,
          m.sourceLine, 0, "모듈 " + m.name + "에 포트가 없습니다",
          "모듈 선언을 확인하세요"));
    }
    for (size_t i = 0; i < m.ports.size(); ++i) {
      const PortInfo& p = m.ports[i];
      checkDuplicate(m, i, out);
      if (p.direction.empty()) {
        out.push_back(portDiag(p, Severity::Error,
            "방향 선언 누락: " + p.name, "input/output/inout를 명시하세요"));
      }
      if (p.parseStatus == "error") {
        out.push_back(portDiag(p, Severity::Error,
            "폭 계산 오류: " + p.name + " - " + p.warning,
            "범위식과 parameter 값을 확인하세요"));
        continue;
      }
      if (p.widthKnown && p.bitDepth <= 0) {
        out.push_back(portDiag(p, Severity::Error,
            "계산된 폭이 0 이하: " + p.name,
            "범위식과 parameter 값을 확인하세요"));
        continue;
      }
      if (p.parseStatus != "unknown") { continue; }
      out.push_back(portDiag(p, Severity::Warning,
          "폭 미정: " + p.name + " - " + p.warning,
          "Bit Depth 열의 원래 식에 필요한 define·parameter를 확인하세요"));
    }
  }
  return out;
}
}  // namespace vpe
