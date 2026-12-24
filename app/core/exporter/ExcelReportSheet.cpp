#include "ExcelSheets.h"
#include <cstdint>

#ifdef VPE_HAS_XLSXWRITER
namespace vpe {
void writeReportSheet(lxw_workbook* wb, const ExcelBook& book) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Report");
  if (ws == nullptr) { return; }
  lxw_format* bold = workbook_add_format(wb);
  format_set_bold(bold);
  worksheet_write_string(ws, 0, 0, "Item", bold);
  worksheet_write_string(ws, 0, 1, "Value", bold);
  for (size_t i = 0; i < book.reportRows.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    worksheet_write_string(ws, r, 0, book.reportRows[i].item.c_str(),
                           nullptr);
    worksheet_write_string(ws, r, 1, book.reportRows[i].value.c_str(),
                           nullptr);
  }
  worksheet_freeze_panes(ws, 1, 0);
  worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(book.reportRows.size()), 1);
  worksheet_set_column(ws, 0, 0, 28, nullptr);
  worksheet_set_column(ws, 1, 1, 90, nullptr);
}
}  // namespace vpe
#endif
