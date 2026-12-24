#include "ExcelWriter.h"

#ifdef VPE_HAS_XLSXWRITER
#include "ExcelSheets.h"
#include "SheetNames.h"

namespace vpe {
bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error) {
  lxw_workbook_options opts{};
  opts.strings_to_formulas = 0;
  opts.strings_to_urls = 0;
  lxw_workbook* wb = workbook_new_opt(path.c_str(), &opts);
  if (wb == nullptr) {
    error = "Excel 파일을 만들 수 없음: " + path;
    return false;
  }
  std::vector<std::string> mods;
  for (const ModuleInfo& m : book.modules) { mods.push_back(m.name); }
  std::vector<std::string> names = makePortsSheetNames(mods);
  for (size_t i = 0; i < book.modules.size(); ++i) {
    writePortsSheet(wb, names[i], book.modules[i]);
  }
  writeDetailsSheet(wb, book);
  writeReportSheet(wb, book);
  writeChangesSheet(wb, book);
  lxw_error err = workbook_close(wb);
  if (err != LXW_NO_ERROR) {
    error = "Excel 저장 실패: " + path;
    return false;
  }
  return true;
}
}  // namespace vpe
#else
namespace vpe {
bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error) {
  (void)path;
  (void)book;
  error = "libxlsxwriter가 연결되지 않았습니다";
  return false;
}
}  // namespace vpe
#endif
