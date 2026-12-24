#include "ReportBuilder.h"
#include <string>
#include "PortsTable.h"

namespace vpe {
namespace {
std::string joinList(const std::vector<std::string>& v,
                     const std::string& sep) {
  std::string out;
  for (size_t i = 0; i < v.size(); ++i) {
    if (i > 0) { out += sep; }
    out += v[i];
  }
  return out;
}

int countSeverity(const std::vector<Diagnostic>& d, Severity s) {
  int n = 0;
  for (const Diagnostic& x : d) {
    if (x.severity == s) { ++n; }
  }
  return n;
}

std::string llmText(const LlmCheckResult& r) {
  std::string s = r.status == LlmStatus::Passed ? "일치" :
                  r.status == LlmStatus::Mismatch ? "불일치-확인 필요" :
                  r.status == LlmStatus::Failed ? "실패" : "건너뜀";
  s += " | 모델: " + r.model;
  if (!r.summary.empty()) { s += " | " + r.summary; }
  for (const std::string& e : r.errors) { s += " | 오류: " + e; }
  for (const std::string& w : r.warnings) { s += " | 경고: " + w; }
  if (!r.detail.empty()) { s += " | " + r.detail; }
  return s;
}
}  // namespace

std::vector<ReportRow> buildReportRows(const ExtractResult& result,
                                       const ExtractConfig& config,
                                       const std::string& generatedAt) {
  std::vector<ReportRow> rows;
  int totalPorts = 0;
  for (const ModuleInfo& m : result.modules) {
    totalPorts += static_cast<int>(m.ports.size());
  }
  rows.push_back({"원본 파일", result.inputFile});
  rows.push_back({"생성 시간", generatedAt});
  rows.push_back({"발견한 모듈 수",
                  std::to_string(result.moduleCountFound)});
  rows.push_back({"모듈 수", std::to_string(result.modules.size())});
  for (const ModuleInfo& m : result.modules) {
    std::string v = "선택 이유: " + m.selectionReason + " | 원본: " +
        m.sourceFile + ":" + std::to_string(m.sourceLine) + " | 포트 " +
        std::to_string(m.ports.size()) + "개";
    rows.push_back({"모듈 " + m.name, v});
  }
  rows.push_back({"포트 수", std::to_string(totalPorts)});
  rows.push_back({"오류 수",
      std::to_string(countSeverity(result.diagnostics, Severity::Error))});
  rows.push_back({"경고 수",
      std::to_string(countSeverity(result.diagnostics, Severity::Warning))});
  rows.push_back({"사용한 define", joinList(result.definesUsed, ", ")});
  rows.push_back({"parser 버전", result.parserVersion});
  for (const LlmCheckResult& r : result.llmResults) {
    rows.push_back({"LLM " + r.moduleName, llmText(r)});
  }
  for (const auto& kv : result.recomputedValues) {
    rows.push_back({"unknown 재계산 입력", kv.first + "=" +
        std::to_string(kv.second)});
  }
  for (const Diagnostic& d : result.diagnostics) {
    std::string v = std::string(severityText(d.severity)) + " [" +
        d.stage + "] " + d.file + ":" + std::to_string(d.line) + ":" +
        std::to_string(d.column) + " " + d.message;
    if (!d.fixHint.empty()) { v += " / 해결: " + d.fixHint; }
    rows.push_back({"진단", v});
  }
  (void)config;
  return rows;
}
}  // namespace vpe
