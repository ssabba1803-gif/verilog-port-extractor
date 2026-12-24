#include "../parser/VerilogPreflight.h"
#include "../validator/DiagnosticMapper.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
void addPolicyErrors(const PreparedInputs& prep, ExtractResult& res) {
  for (const SourceText& st : prep.sources) {
    for (const VerilogIssue& issue : checkVerilogSource(st.text)) {
      res.diagnostics.push_back(makeDiag(Severity::Error, "정책", st.path,
          issue.line, issue.column, issue.message,
          "Verilog-2005 단일 .v 파일만 지원합니다"));
    }
  }
}

std::vector<std::string> keepModuleNames(const ExtractConfig& cfg,
                                         const FrontendResult& fr) {
  if (!cfg.topModules.empty()) { return cfg.topModules; }
  std::vector<std::string> roots;
  for (const RawModule& m : fr.modules) {
    if (!m.instantiatedByOther) { roots.push_back(m.name); }
  }
  if (roots.size() == 1) { return roots; }
  return {};
}
}  // namespace pipeline
}  // namespace vpe
