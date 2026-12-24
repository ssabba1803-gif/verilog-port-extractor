#include "ExcelSheets.h"
#include <cstdint>
#include <string>

#ifdef VPE_HAS_XLSXWRITER
#include "PortsTable.h"

namespace vpe {
void writePortsSheet(lxw_workbook* wb, const std::string& name,
                     const ModuleInfo& module) {
  lxw_worksheet* ws = workbook_add_worksheet(wb, name.c_str());
  if (ws == nullptr) { return; }
  lxw_format* bold = workbook_add_format(wb);
  format_set_bold(bold);
  const char* headers[4] = {"Direction", "Bit Depth", "Signal Name",
                            "Description"};
  for (int c = 0; c < 4; ++c) {
    worksheet_write_string(ws, 0, c, headers[c], bold);
  }
  auto rows = buildPortsRows(module);
  for (size_t i = 0; i < rows.size(); ++i) {
    uint32_t r = static_cast<uint32_t>(i) + 1;
    const PortsRow& row = rows[i];
    worksheet_write_string(ws, r, 0, row.direction.c_str(), nullptr);
    if (isNumericText(row.bitDepth)) {
      worksheet_write_number(ws, r, 1, std::stod(row.bitDepth), nullptr);
    } else {
      worksheet_write_string(ws, r, 1, row.bitDepth.c_str(), nullptr);
    }
    worksheet_write_string(ws, r, 2, row.name.c_str(), nullptr);
    worksheet_write_string(ws, r, 3, row.description.c_str(), nullptr);
  }
  worksheet_freeze_panes(ws, 1, 0);
  worksheet_autofilter(ws, 0, 0, static_cast<uint32_t>(rows.size()), 3);
  worksheet_set_column(ws, 0, 0, 10, nullptr);
  worksheet_set_column(ws, 1, 1, 10, nullptr);
  worksheet_set_column(ws, 2, 2, 24, nullptr);
  worksheet_set_column(ws, 3, 3, 60, nullptr);
}
}  // namespace vpe
#endif
