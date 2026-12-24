#include <filesystem>
#include "../exporter/ExcelWriter.h"
#include "../exporter/ReportBuilder.h"
#include "../exporter/TextReportWriter.h"
#include "../file_guard/FileGuard.h"
#include "../file_guard/PathUtil.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
namespace {
bool moveToBackup(const OutputPlan& plan, std::string& error) {
  if (plan.backupPath.empty()) { return true; }
  return moveReplace(plan.finalPath, plan.backupPath, error);
}

void restoreBackup(const OutputPlan& plan) {
  if (plan.backupPath.empty()) { return; }
  std::string ignored;
  moveReplace(plan.backupPath, plan.finalPath, ignored);
}
}  // namespace

std::string rollbackExcel(const OutputPlan& xp, bool& restored) {
  std::string rbErr;
  const bool hadBackup = !xp.backupPath.empty();
  if (hadBackup) {
    restored = moveReplace(xp.backupPath, xp.finalPath, rbErr);
  } else {
    restored = removeFile(xp.finalPath);
    rbErr = "삭제 실패";
  }
  if (restored) {
    return hadBackup ? "이전 파일 복원됨: " + xp.finalPath
                     : "새 파일 삭제됨: " + xp.finalPath;
  }
  return hadBackup
      ? "백업 복원 실패: " + xp.finalPath + " / 백업 " +
        xp.backupPath + " (" + rbErr + ")"
      : "새 파일 삭제 실패: " + xp.finalPath + " (파일 남아 있음)";
}

std::string outDirOf(const ExtractConfig& cfg, const std::string& input) {
  if (!cfg.outputDir.empty()) { return cfg.outputDir; }
  return pathToUtf8(pathFromUtf8(input).parent_path());
}

bool commitPlan(const OutputPlan& plan, std::string& error) {
  if (!moveToBackup(plan, error)) { return false; }
  if (moveReplace(plan.tempPath, plan.finalPath, error)) { return true; }
  restoreBackup(plan);
  removeFile(plan.tempPath);
  return false;
}

bool writePair(const std::string& xlsxTemp, const std::string& txtTemp,
               const ExtractConfig& cfg, const ExtractResult& res,
               std::string& error) {
  std::vector<ReportRow> rows = buildReportRows(res, cfg, res.generatedAt);
  ExcelBook book;
  book.modules = res.modules;
  book.changes = res.changes;
  book.reportRows = rows;
  if (!writeExcelWorkbook(xlsxTemp, book, error)) { return false; }
  if (!writeReportText(txtTemp, rows)) {
    error = "txt 보고서를 쓰지 못함: " + txtTemp;
    return false;
  }
  return true;
}
}  // namespace pipeline
}  // namespace vpe
