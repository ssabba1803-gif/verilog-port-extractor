#include "PreviousInternal.h"
#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <sstream>
#include <string>
namespace vpe {
namespace xlsdetail {
std::string cellText(OpenXLSX::XLWorksheet& ws, uint32_t r, uint16_t c) {
  auto cell = ws.cell(OpenXLSX::XLCellReference(r, c));
  auto type = cell.value().type();
  if (type == OpenXLSX::XLValueType::Empty) { return ""; }
  if (type == OpenXLSX::XLValueType::String) {
    return cell.value().get<std::string>();
  }
  if (type == OpenXLSX::XLValueType::Integer) {
    return std::to_string(cell.value().get<int64_t>());
  }
  if (type == OpenXLSX::XLValueType::Float) {
    std::ostringstream ss;
    ss << cell.value().get<double>();
    return ss.str();
  }
  return "";
}
void readDetails(OpenXLSX::XLDocument& doc,
                 std::vector<DetailRow>& out) {
  auto wb = doc.workbook();
  if (!wb.sheetExists("Details")) { return; }
  auto ws = wb.worksheet("Details");
  uint32_t last = ws.rowCount();
  for (uint32_t r = 2; r <= last; ++r) {
    DetailRow d;
    d.moduleName = cellText(ws, r, 1);
    d.name = cellText(ws, r, 6);
    d.comment = cellText(ws, r, 13);
    if (d.name.empty()) { continue; }
    out.push_back(d);
  }
}
DetailIndex indexDetails(const std::vector<DetailRow>& rows) {
  DetailIndex index;
  for (size_t i = 0; i < rows.size(); ++i) {
    index.byName[rows[i].name].push_back(i);
  }
  return index;
}
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const DetailIndex& index,
                      const std::string& sheet, const std::string& name) {
  if (sheet.rfind("Ports_", 0) == 0) { return sheet.substr(6); }
  auto it = index.byName.find(name);
  if (it == index.byName.end()) { return ""; }
  return rows[it->second.front()].moduleName;
}
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const std::string& sheet, const std::string& name) {
  if (sheet.rfind("Ports_", 0) == 0) { return sheet.substr(6); }
  for (const DetailRow& d : rows) {
    if (d.name == name) { return d.moduleName; }
  }
  return "";
}
std::string commentFor(const std::vector<DetailRow>& rows,
                       const std::string& module, const std::string& name) {
  for (const DetailRow& d : rows) {
    if (d.name != name) { continue; }
    if (!module.empty() && d.moduleName != module) { continue; }
    return d.comment;
  }
  return "";
}
std::string commentFor(const std::vector<DetailRow>& rows,
                       const DetailIndex& index,
                       const std::string& module, const std::string& name) {
  auto it = index.byName.find(name);
  if (it == index.byName.end()) { return ""; }
  for (size_t row : it->second) {
    if (!module.empty() && rows[row].moduleName != module) { continue; }
    return rows[row].comment;
  }
  return "";
}
}  // namespace xlsdetail
}  // namespace vpe
#endif
