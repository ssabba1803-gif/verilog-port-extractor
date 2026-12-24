#include <filesystem>
#include "../exporter/DiffEngine.h"
#include "../exporter/PreviousReader.h"
#include "../exporter/SheetNames.h"
#include "../file_guard/FileGuard.h"
#include "../file_guard/PathUtil.h"
#include "../validator/DiagnosticMapper.h"
#include "../validator/StructureValidator.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
void validateAndDiff(const ExtractConfig& cfg,
                     const PreparedInputs& prep, ExtractResult& res) {
  // 1) 포트 구조 검증
  std::vector<Diagnostic> val = validateModules(res.modules);
  for (const Diagnostic& d : val) { res.diagnostics.push_back(d); }
  res.definesUsed = collectUsedDefines(prep.defines, prep);
  // 2) 같은 이름의 이전 Excel 읽기(백업 전에 비교)
  std::filesystem::path in = pathFromUtf8(res.inputFile);
  std::filesystem::path dir = cfg.outputDir.empty()
      ? in.parent_path() : pathFromUtf8(cfg.outputDir);
  std::filesystem::path prev =
      dir / (outputBaseName(res.inputFile) + ".xlsx");
  std::string prevPath = pathToUtf8(prev);
  if (!fileExists(prevPath)) { return; }
  std::vector<PreviousPort> previous;
  std::string err;
  if (!readPreviousWorkbook(prevPath, previous, err)) {
    res.previousReadError = err;
    res.diagnostics.push_back(makeDiag(Severity::Warning, "비교",
        prevPath, 0, 0, err + " - 비교 없이 저장합니다",
        "확인 후 저장하면 이전 파일은 백업으로 보존됩니다"));
    return;
  }
  DiffOutput diff = diffAgainstPrevious(previous, res.modules);
  res.changes = diff.changes;
  res.keptDescriptions = diff.keptDescriptions;
  applyKeptDescriptions(res.modules, diff.keptDescriptions);
}
}  // namespace pipeline
}  // namespace vpe
