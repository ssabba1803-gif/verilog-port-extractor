#include "ExcelSheets.h"
#include <cstdint>

#ifdef VPE_HAS_XLSXWRITER
namespace vpe {
void writeChangesSheet(lxw_workbook* wb, const ExcelBook& book) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Changes");
  if (ws == nullptr) { return; }
  lxw_format* bold = workbook_add_format(wb);
  format_set_bold(bold);
  const char* headers[6] = {"Module Name", "Change", "Signal Name",
                            "Before", "After", "Description"};
  for (int c = 0; c < 6; ++c) {
    worksheet_write_string(ws, 0, static_cast<lxw_col_t>(c), headers[c],
                           bold);
  }
  for (size_t i = 0; i < book.changes.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    const ChangeEntry& e = book.changes[i];
    worksheet_write_string(ws, r, 0, e.moduleName.c_str(), nullptr);
    worksheet_write_string(ws, r, 1, changeKindText(e.kind), nullptr);
    worksheet_write_string(ws, r, 2, e.portName.c_str(), nullptr);
    worksheet_write_string(ws, r, 3, e.before.c_str(), nullptr);
    worksheet_write_string(ws, r, 4, e.after.c_str(), nullptr);
    worksheet_write_string(ws, r, 5, e.removedDescription.c_str(),
                           nullptr);
  }
  worksheet_freeze_panes(ws, 1, 0);
  worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(book.changes.size()), 5);
  worksheet_set_column(ws, 0, 0, 18, nullptr);
  worksheet_set_column(ws, 2, 2, 20, nullptr);
  worksheet_set_column(ws, 5, 5, 50, nullptr);
}
}  // namespace vpe
#endif
