#include "ExcelSheets.h"
#include <cstdint>
#include <string>

#ifdef VPE_HAS_XLSXWRITER
#include "PortsTable.h"

namespace vpe {
namespace {
lxw_error writeBitDepthCell(lxw_worksheet* ws, uint32_t r,
                            const std::string& text) {
  double value = 0.0;
  if (isNumericText(text) && parseDoubleStrict(text, value)) {
    return worksheet_write_number(ws, r, 1, value, nullptr);
  }
  return worksheet_write_string(ws, r, 1, text.c_str(), nullptr);
}
}  // namespace

lxw_error writePortsSheet(lxw_workbook* wb, const std::string& name,
                          const ModuleInfo& module) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, name.c_str());
  if (ws == nullptr) { return LXW_ERROR_PARAMETER_VALIDATION; }
  lxw_format* bold = workbook_add_format(wb);
  if (bold == nullptr) { return LXW_ERROR_MEMORY_MALLOC_FAILED; }
  format_set_bold(bold);
  const char* headers[3] = {"Direction", "Bit Depth", "Signal Name"};
  for (int c = 0; c < 3; ++c) {
    lxw_error err = worksheet_write_string(ws, 0,
        static_cast<lxw_col_t>(c), headers[c], bold);
    if (err != LXW_NO_ERROR) { return err; }
  }
  auto rows = buildPortsRows(module);
  for (size_t i = 0; i < rows.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    const PortsRow& row = rows[i];
    lxw_error err = worksheet_write_string(ws, r, 0,
        row.direction.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
    err = writeBitDepthCell(ws, r, row.bitDepth);
    if (err != LXW_NO_ERROR) { return err; }
    err = worksheet_write_string(ws, r, 2, row.name.c_str(), nullptr);
    if (err != LXW_NO_ERROR) { return err; }
  }
  lxw_error err = worksheet_autofilter(ws, 0, 0,
      static_cast<uint32_t>(rows.size()), 2);
  if (err != LXW_NO_ERROR) { return err; }
  worksheet_freeze_panes(ws, 1, 0);
  err = worksheet_set_column(ws, 0, 0, 12, nullptr);
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 1, 1, 12, nullptr);
  }
  if (err == LXW_NO_ERROR) {
    err = worksheet_set_column(ws, 2, 2, 32, nullptr);
  }
  return err;
}
}  // namespace vpe
#endif
