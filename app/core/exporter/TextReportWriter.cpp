#include "TextReportWriter.h"
#include "../file_guard/TextFile.h"

namespace vpe {
bool writeReportText(const std::string& path,
                     const std::vector<ReportRow>& rows) {
  std::string text = "Verilog-to-Excel 포트 추출 보고서\n";
  for (const ReportRow& r : rows) {
    text += "- " + r.item + ": " + r.value + "\n";
  }
  return writeAllBytes(path, text);
}
}  // namespace vpe
