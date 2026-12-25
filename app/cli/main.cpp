#include <cstdio>
#include <string>
#include <vector>
#include <QCoreApplication>
#ifdef _WIN32
#include <windows.h>
#endif
#include "CliOptions.h"
#include "../core/file_guard/TempPaths.h"
#include "../core/file_guard/TimeStamp.h"
#include "../core/parser/SlangFrontend.h"
#include "../core/pipeline/ExtractPipeline.h"

namespace {
void printDiagnostics(const vpe::ExtractResult& res) {
  for (const vpe::Diagnostic& d : res.diagnostics) {
    std::fprintf(d.severity == vpe::Severity::Error ? stderr : stdout,
        "[%s] %s:%d:%d %s%s%s\n", vpe::severityText(d.severity),
        d.file.c_str(), d.line, d.column, d.message.c_str(),
        d.fixHint.empty() ? "" : " / 해결: ", d.fixHint.c_str());
  }
}

void printSummary(const vpe::ExtractResult& res) {
  int ports = 0;
  for (const vpe::ModuleInfo& m : res.modules) {
    ports += static_cast<int>(m.ports.size());
  }
  std::printf("모듈 %zu개, 포트 %d개, 상태 %s\n", res.modules.size(),
              ports, res.status.c_str());
  std::printf("Excel: %s\n보고서: %s\n", res.outputs.xlsx.c_str(),
              res.outputs.report.c_str());
}
}  // namespace

int main(int argc, char** argv) {
  QCoreApplication app(argc, argv);
  QCoreApplication::setOrganizationName("SolSol");
  QCoreApplication::setApplicationName("VerilogPortExtractor");
#ifdef _WIN32
  // 콘솔과 인자 모두 UTF-8로 다룬다(한글 경로·메시지).
  SetConsoleOutputCP(CP_UTF8);
#endif
  std::vector<std::string> args;
  for (const QString& a : QCoreApplication::arguments()) {
    args.push_back(a.toStdString());
  }
  CliOptionsResult opt = parseCli(args);
  if (opt.help) { printCliUsage(); return 0; }
  if (!opt.ok) {
    std::fprintf(stderr, "%s\n", opt.error.c_str());
    return 2;
  }
  vpe::SlangFrontend fe;
  vpe::ExtractResult res = vpe::analyzeInputs(opt.config, fe,
                                              vpe::tempBaseDir());
  printDiagnostics(res);
  if (res.status == "error") { return 2; }
  std::string err;
  if (!vpe::saveExtractOutputs(opt.config, res, vpe::nowStamp(), err)) {
    std::fprintf(stderr, "저장 실패: %s\n", err.c_str());
    return 2;
  }
  printSummary(res);
  return res.status == "warning" ? 1 : 0;
}
