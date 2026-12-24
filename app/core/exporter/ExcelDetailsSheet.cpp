#include "ExcelSheets.h"
#include <cstdint>
#include <string>

#ifdef VPE_HAS_XLSXWRITER
#include "PortsTable.h"

namespace vpe {
void writeDetailsSheet(lxw_workbook* wb, const ExcelBook& book) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, "Details");
  if (ws == nullptr) { return; }
  lxw_format* bold = workbook_add_format(wb);
  format_set_bold(bold);
  const char* headers[13] = {"Module Name", "Source File", "Source Line",
      "Direction", "Bit Depth", "Signal Name", "Original Declaration",
      "Range", "Array", "Data Type", "Parse Status", "Warning", "Comment"};
  for (int c = 0; c < 13; ++c) {
    worksheet_write_string(ws, 0, static_cast<lxw_col_t>(c), headers[c],
                           bold);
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
      bool numeric = (c == 2) || (c == 4 && isNumericText(*cols[c]));
      if (numeric) {
        worksheet_write_number(ws, r, static_cast<lxw_col_t>(c),
            std::stod(*cols[c]), nullptr);
        continue;
      }
      worksheet_write_string(ws, r, static_cast<lxw_col_t>(c),
          cols[c]->c_str(), nullptr);
    }
  }
  worksheet_freeze_panes(ws, 1, 0);
  worksheet_autofilter(ws, 0, 0, static_cast<uint32_t>(rows.size()), 12);
  worksheet_set_column(ws, 0, 0, 18, nullptr);
  worksheet_set_column(ws, 1, 1, 30, nullptr);
  worksheet_set_column(ws, 5, 5, 20, nullptr);
  worksheet_set_column(ws, 6, 6, 36, nullptr);
  worksheet_set_column(ws, 12, 12, 50, nullptr);
}
}  // namespace vpe
#endif
