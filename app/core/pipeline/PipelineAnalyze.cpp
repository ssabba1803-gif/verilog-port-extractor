#include "../file_guard/TimeStamp.h"
#include "../validator/DiagnosticMapper.h"
#include "../validator/StructureValidator.h"
#include "ExtractPipeline.h"
#include "PipelineInternal.h"

namespace vpe {
using namespace pipeline;
namespace {
void notify(const ProgressFn& fn, int step, const char* state) {
  if (!fn) { return; }
  fn(step, state);
}
}  // namespace

ExtractResult analyzeInputs(const ExtractConfig& cfg, Frontend& frontend,
                            const std::string& tempBase,
                            const ProgressFn& progress) {
  ExtractResult res;
  res.inputFile = cfg.inputFiles.empty() ? "" : cfg.inputFiles[0];
  res.generatedAt = nowDisplay();
  for (const auto& kv : cfg.parameterOverrides) {
    res.recomputedValues[kv.first] = kv.second;
  }
  // 1) 파일 읽기 + UTF-8 통일
  notify(progress, 0, "progress");
  std::string workDir = makeUniqueTempDir(tempBase);
  if (workDir.empty()) {
    addError(res, "읽기", res.inputFile, "임시 작업 폴더 생성 실패");
    notify(progress, 0, "error");
    finishStatus(res);
    return res;
  }
  PreparedInputs prep = prepareInputs(cfg, workDir);
  for (const Diagnostic& d : prep.diagnostics) { res.diagnostics.push_back(d); }
  for (const SourceText& st : prep.sources) {
    validateSourceText(st.path, st.text, res.diagnostics);
  }
  if (!prep.ok || hasErrors(res)) {
    notify(progress, 0, "error");
    cleanupPrepared(prep);
    finishStatus(res);
    return res;
  }
  notify(progress, 0, "done");
  // 2) slang 전처리·파싱
  notify(progress, 1, "progress");
  FrontendOptions fo;
  fo.utf8Files = prep.utf8Files;
  fo.includeDirs = prep.includeDirs;
  fo.defines = prep.defines;
  if (!cfg.topModules.empty()) { fo.topModule = cfg.topModules[0]; }
  FrontendResult fr = frontend.run(fo);
  res.parserVersion = fr.parserVersion;
  for (const RawDiagnostic& rd : fr.diagnostics) {
    res.diagnostics.push_back(mapSlangDiagnostic(rd));
  }
  if (!fr.fatalError.empty() && !hasErrors(res)) {
    addError(res, "파싱", res.inputFile, fr.fatalError,
             "의존 라이브러리와 소스를 확인하세요");
  }
  bool parsedNothing = fr.modules.empty() && !hasErrors(res);
  if (parsedNothing) {
    addError(res, "파싱", res.inputFile, "모듈을 찾지 못했습니다");
  }
  if (hasErrors(res)) {
    notify(progress, 1, "error");
    cleanupPrepared(prep);
    finishStatus(res);
    return res;
  }
  notify(progress, 1, "done");
  // 3) 모듈 선택 → 포트 추출 → 검증 → 이전 결과 비교
  notify(progress, 2, "progress");
  fillModules(cfg, prep, fr, res);
  cleanupPrepared(prep);
  finishStatus(res);
  if (res.status == "error") {
    notify(progress, 2, res.needsModuleChoice ? "warning" : "error");
    return res;
  }
  notify(progress, 2, "done");
  notify(progress, 3, "progress");
  notify(progress, 3, "done");
  notify(progress, 4, "progress");
  notify(progress, 4, "done");
  return res;
}
}  // namespace vpe
