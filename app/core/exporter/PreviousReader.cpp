#include "PreviousReader.h"

#ifdef VPE_HAS_OPENXLSX
#include <cstdint>
#include <exception>
#include "PreviousInternal.h"

namespace vpe {
bool readPreviousWorkbook(const std::string& path,
                          std::vector<PreviousPort>& out,
                          std::string& error) {
  out.clear();
  try {
    OpenXLSX::XLDocument doc;
    doc.open(path);
    std::vector<xlsdetail::DetailRow> details;
    xlsdetail::readDetails(doc, details);
    xlsdetail::DetailIndex detailIndex = xlsdetail::indexDetails(details);
    auto wb = doc.workbook();
    for (const std::string& sheet : wb.worksheetNames()) {
      bool isPorts = sheet == "Ports" || sheet.rfind("Ports_", 0) == 0;
      if (!isPorts) { continue; }
      auto ws = wb.worksheet(sheet);
      uint32_t last = ws.rowCount();
      for (uint32_t r = 2; r <= last; ++r) {
        PreviousPort p;
        p.sheetName = sheet;
        p.direction = xlsdetail::cellText(ws, r, 1);
        p.bitDepth = xlsdetail::cellText(ws, r, 2);
        p.name = xlsdetail::cellText(ws, r, 3);
        p.description = xlsdetail::cellText(ws, r, 4);
        if (p.name.empty()) { continue; }
        p.moduleName = xlsdetail::moduleFor(details, detailIndex, sheet,
                                            p.name);
        p.comment = xlsdetail::commentFor(details, detailIndex, p.moduleName,
                                          p.name);
        // 3열 Ports 시트에는 Description이 없어 Details 주석으로 보완한다.
        if (p.description.empty()) { p.description = p.comment; }
        out.push_back(p);
      }
    }
    doc.close();
    return true;
  } catch (const std::exception& e) {
    error = std::string("이전 Excel 읽기 실패: ") + e.what();
    return false;
  }
}
}  // namespace vpe
#else
namespace vpe {
bool readPreviousWorkbook(const std::string& path,
                          std::vector<PreviousPort>& out,
                          std::string& error) {
  (void)path;
  out.clear();
  error = "OpenXLSX가 연결되지 않았습니다";
  return false;
}
}  // namespace vpe
#endif
