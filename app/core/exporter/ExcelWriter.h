#pragma once
#include <string>
#include "ExcelBook.h"

namespace vpe {
bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error);
}  // namespace vpe
