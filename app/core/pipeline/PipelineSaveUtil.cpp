#include <filesystem>
#include "../exporter/ExcelWriter.h"
#include "../exporter/ReportBuilder.h"
#include "../exporter/TextReportWriter.h"
#include "../file_guard/PathUtil.h"
#include "PipelineInternal.h"

namespace vpe {
namespace pipeline {
std::string outDirOf(const ExtractConfig& cfg, const std::string& input) {
  namespace fs = std::filesystem;
  fs::path dir = cfg.outputDir.empty() ? pathFromUtf8(input).parent_path()
                                      : pathFromUtf8(cfg.outputDir);
  if (dir.empty()) { dir = fs::current_path(); }
  std::error_code ec;
  fs::create_directories(dir, ec);
  return pathToUtf8(fs::absolute(dir, ec));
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
