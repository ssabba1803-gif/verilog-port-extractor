#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "../types/PreviousPort.h"

#ifdef VPE_HAS_OPENXLSX
#include <OpenXLSX.hpp>

namespace vpe {
namespace xlsdetail {
struct DetailRow {
  std::string moduleName;
  std::string name;
  std::string comment;
};

std::string cellText(OpenXLSX::XLWorksheet& ws, uint32_t r, uint32_t c);
void readDetails(OpenXLSX::XLDocument& doc,
                 std::vector<DetailRow>& out);
std::string moduleFor(const std::vector<DetailRow>& rows,
                      const std::string& sheet, const std::string& name);
std::string commentFor(const std::vector<DetailRow>& rows,
                       const std::string& module, const std::string& name);
}  // namespace xlsdetail
}  // namespace vpe
#endif
