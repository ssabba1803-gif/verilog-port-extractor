#include "ExcelSheets.h"
#include <cstdint>
#include <string>

#ifdef VPE_HAS_XLSXWRITER
#include "PortsTable.h"

namespace vpe {
lxw_error writeDetailsSheet(lxw_workbook* wb, const ExcelBook& book) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Details");
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  const char* headers[13] = {"Module Name", "Source File", "Source Line",
      "Direction", "Bit Depth", "Signal Name", "Original Declaration",
      "Range", "Array", "Data Type", "Parse Status", "Warning", "Comment"};
  for (int c = 0; c < 13; ++c) {
    lxw_error err = worksheet_write_string(ws, 0,
        static_cast<lxw_col_t>(c), headers[c], bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  auto rows = buildDetailsRows(book.modules);
  for (size_t i = 0; i < rows.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    const DetailsRow& d = rows[i];
    const std::string* cols[13] = {&d.moduleName, &d.sourceFile,
        &d.sourceLine, &d.direction, &d.bitDepth, &d.signalName,
        &d.declaration, &d.range, &d.array, &d.dataType, &d.parseStatus,
        &d.warning, &d.comment};
    for (int c = 0; c < 13; ++c) {
      const std::string& text = *cols[c];
      double value = 0.0;
      bool numeric = (c == 2) || (c == 4 && isNumericText(text));
      lxw_error err = LXW_NO_ERROR;
      if (numeric && parseDoubleStrict(text, value)) {
        err = worksheet_write_number(ws, r, static_cast<lxw_col_t>(c),
                                     value, nullptr);
      } else {
        err = worksheet_write_string(ws, r, static_cast<lxw_col_t>(c),
                                     text.c_str(), nullptr);
      }
      if (err != LXW_NO_ERROR) { return err; }
    }
  }
  lxw_error err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(rows.size()), 12);
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  err = worksheet_set_column(ws, 0, 0, 18, nullptr);
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 1, 1, 30, nullptr);
  }
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 5, 5, 20, nullptr);
  }
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 6, 6, 36, nullptr);
  }
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 12, 12, 50, nullptr);
  }
  return err;
}
}  // namespace vpe
#endif
