#include "ExcelSheets.h"
#include <cstdint>

#ifdef VPE_HAS_XLSXWRITER
namespace vpe {
lxw_error writeReportSheet(lxw_workbook* wb, const ExcelBook& book) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Report");
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  lxw_error err = worksheet_write_string(ws, 0, 0, "Item", bold);
  if (err != LXW_NO_ERROR) { return err; }
  err = worksheet_write_string(ws, 0, 1, "Value", bold);
  if (err != LXW_NO_ERROR) { return err; }
  for (size_t i = 0; i < book.reportRows.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    err = worksheet_write_string(ws, r, 0,
        book.reportRows[i].item.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 1,
        book.reportRows[i].value.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
  }
  err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(book.reportRows.size()), 1);
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  err = worksheet_set_column(ws, 0, 0, 28, nullptr);
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 1, 1, 90, nullptr);
  }
  return err;
}
}  // namespace vpe
#endif
