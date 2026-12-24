#include "../exporter/SheetNames.h"
#include "../file_guard/FileGuard.h"
#include "../file_guard/FileLockChecker.h"
#include "../file_guard/TimeStamp.h"
#include "ExtractPipeline.h"
#include "PipelineInternal.h"

namespace vpe {
using namespace pipeline;

bool saveExtractOutputs(const ExtractConfig& cfg, ExtractResult& result,
                        const std::string& stamp, std::string& error) {
  std::string dir = outDirOf(cfg, result.inputFile);
  std::string base = outputBaseName(result.inputFile);
  std::string xFinal = dir + "/" + base + ".xlsx";
  std::string tFinal = dir + "/" + base + "_report.txt";
  OutputPlan xp = planOutput(dir, base, ".xlsx", fileExists(xFinal),
                             isFileLocked(xFinal), stamp);
  OutputPlan tp = planOutput(dir, base + "_report", ".txt",
                             fileExists(tFinal), isFileLocked(tFinal), stamp);
  result.generatedAt = nowDisplay();
  std::string err;
  if (!writePair(xp.tempPath, tp.tempPath, cfg, result, err)) {
    removeFile(xp.tempPath);
    removeFile(tp.tempPath);
    error = err;
    return false;
  }
  if (!commitPlan(xp, err)) {
    error = err;
    return false;
  }
  if (!commitPlan(tp, err)) {
    bool restored = false;
    std::string rb = rollbackExcel(xp, restored);
    std::string txtState = fileExists(tp.finalPath) ? "있음" : "없음";
    error = err + " / Excel 롤백: " + rb + " / TXT(" + tp.finalPath +
            ") " + txtState + (fileExists(tp.tempPath)
                ? " / 임시 파일 남음: " + tp.tempPath : "");
    error = (restored ? "" : "양쪽 파일 상태 확인 필요 — ") + error;
    return false;
  }
  result.outputs.xlsx = xp.finalPath;
  result.outputs.xlsxBackup = xp.backupPath;
  result.outputs.report = tp.finalPath;
  result.outputs.reportBackup = tp.backupPath;
  result.xlsxSnapshot = takeSnapshot(xp.finalPath);
  result.reportSnapshot = takeSnapshot(tp.finalPath);
  result.saved = true;
  return true;
}

bool rewriteAfterLlm(const ExtractConfig& cfg, ExtractResult& result,
                     const std::string& stamp, std::string& note) {
  if (result.outputs.xlsx.empty()) {
    note = "저장된 결과가 없습니다";
    return false;
  }
  std::string dir = outDirOf(cfg, result.inputFile);
  std::string base = outputBaseName(result.inputFile);
  std::string xTemp = dir + "/" + base + ".recheck_" + stamp + ".xlsx";
  std::string tTemp = dir + "/" + base + "_report.recheck_" + stamp + ".txt";
  result.generatedAt = nowDisplay();
  std::string err;
  if (!writePair(xTemp, tTemp, cfg, result, err)) { note = err; return false; }
  // 점검 뒤: 백업은 또 만들지 않고, 바뀌었으면 _checked로 저장한다.
  std::string xOut;
  std::string tOut;
  bool okX = commitCheckedWrite(result.outputs.xlsx, xTemp,
      result.xlsxSnapshot, stamp, xOut, err);
  bool okT = commitCheckedWrite(result.outputs.report, tTemp,
      result.reportSnapshot, stamp, tOut, err);
  if (!okX || !okT) { note = err; return false; }
  if (xOut != result.outputs.xlsx) {
    note = "점검 사이 파일이 수정/열려 있어 " + xOut +
           " 로 저장했습니다";
  }
  result.outputs.xlsx = xOut;
  result.outputs.report = tOut;
  result.xlsxSnapshot = takeSnapshot(xOut);
  result.reportSnapshot = takeSnapshot(tOut);
  return true;
}
}  // namespace vpe
