#include <filesystem>
#include "../exporter/ExcelWriter.h"
#include "../exporter/ReportBuilder.h"
#include "../exporter/TextReportWriter.h"
#include "../file_guard/PathUtil.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
std::string outDirOf(const ExtractConfig& cfg, const std::string& input) {
  if (!cfg.outputDir.empty()) { return cfg.outputDir; }
  return pathToUtf8(pathFromUtf8(input).parent_path());
}

bool writePair(const std::string& xlsxTemp, const std::string& txtTemp,
               const ExtractConfig& cfg, const ExtractResult& res,
               std::string& error) {
  // Excel과 TXT가 같은 행 목록과 생성 시각을 공유한다.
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
