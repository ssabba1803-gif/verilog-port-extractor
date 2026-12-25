#include "ExcelSheets.h"
#include <cstdint>

#ifdef VPE_HAS_XLSXWRITER
namespace vpe {
lxw_error writeChangesSheet(lxw_workbook* wb, const ExcelBook& book) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Changes");
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  const char* headers[6] = {"Module Name", "Change", "Signal Name",
                            "Before", "After", "Description"};
  for (int c = 0; c < 6; ++c) {
    lxw_error err = worksheet_write_string(ws, 0,
        static_cast<lxw_col_t>(c), headers[c], bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  for (size_t i = 0; i < book.changes.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    const ChangeEntry& e = book.changes[i];
    lxw_error err = worksheet_write_string(ws, r, 0,
        e.moduleName.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 1, changeKindText(e.kind), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 2, e.portName.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 3, e.before.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 4, e.after.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 5, e.removedDescription.c_str(),
                                 nullptr);
    if (err != LXW_NO_ERROR) { return err; }
  }
  lxw_error err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(book.changes.size()), 5);
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  err = worksheet_set_column(ws, 0, 0, 18, nullptr);
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 2, 2, 20, nullptr);
  }
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 5, 5, 50, nullptr);
  }
  return err;
}
}  // namespace vpe
#endif
