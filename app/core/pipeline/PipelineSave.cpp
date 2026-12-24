#include <filesystem>
#include "../exporter/SheetNames.h"
#include "../file_guard/FileGuard.h"
#include "../file_guard/FileLockChecker.h"
#include "../file_guard/PathUtil.h"
#include "../file_guard/TimeStamp.h"
#include "ExtractPipeline.h"
#include "PipelineCommit.h"
#include "PipelineInternal.h"

namespace vpe {
using namespace pipeline;

bool saveExtractOutputs(const ExtractConfig& cfg, ExtractResult& result,
                        const std::string& stamp, std::string& error) {
  const std::string dir = outDirOf(cfg, result.inputFile);
  const std::string base = outputBaseName(result.inputFile);
  const std::filesystem::path outputDir = pathFromUtf8(dir);
  const std::string xFinal = pathToUtf8(outputDir / (base + ".xlsx"));
  const std::string tFinal =
      pathToUtf8(outputDir / (base + "_report.txt"));
  OutputPlan xp = planOutput(dir, base, ".xlsx", fileExists(xFinal),
                             isFileLocked(xFinal), stamp);
  OutputPlan tp = planOutput(dir, base + "_report", ".txt",
                             fileExists(tFinal), isFileLocked(tFinal), stamp);
  result.generatedAt = nowDisplay();
  std::string err;
  // 1) 임시 파일 쌍을 먼저 완성한다. 실패하면 기존 파일은 건드리지 않는다.
  if (!writePair(xp.tempPath, tp.tempPath, cfg, result, err)) {
    cleanupTemps(xp, tp);
    error = err + " (임시 파일 정리됨, 기존 파일 유지)";
    return false;
  }
  // 2) 최종 파일 교체. 한쪽이라도 실패하면 양쪽 상태를 오류에 남긴다.
  if (!commitPairOutputs(xp, tp, err)) {
    error = err;
    return false;
  }
  result.outputs.xlsx = xp.finalPath;
  result.outputs.xlsxBackup = xp.backupPath;
  result.outputs.report = tp.finalPath;
  result.outputs.reportBackup = tp.backupPath;
  result.saved = true;
  return true;
}
}  // namespace vpe
