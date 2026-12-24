#include "ExcelWriter.h"

#ifdef VPE_HAS_XLSXWRITER
#include <algorithm>
#include <filesystem>
#include "ExcelSheets.h"
#include "SheetNames.h"
#ifdef _WIN32
#include "../file_guard/FileGuard.h"
#include "../file_guard/TimeStamp.h"
#endif

namespace vpe {
namespace {
#ifdef _WIN32
std::string asciiTempPath(const std::string& finalPath) {
  namespace fs = std::filesystem;
  const fs::path target(std::u8string(finalPath.begin(), finalPath.end()));
  const fs::path dir = target.parent_path();
  const std::u8string dirU8 = dir.u8string();
  const bool asciiDir = !dirU8.empty() &&
      std::all_of(dirU8.begin(), dirU8.end(),
                  [](char8_t c) { return c < 0x80; });
  const std::string name = "vpe_" + nowStamp() + ".xlsx";
  if (asciiDir) { return (dir / name).string(); }
  return (fs::temp_directory_path() / name).string();
}
#endif
}  // namespace

bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error) {
#ifdef _WIN32
  const std::string writePath = asciiTempPath(path);
#else
  const std::string writePath = path;
#endif
  lxw_workbook_options opts{};
  // libxlsxwriter 1.2.2의 lxw_workbook_options에는 strings_to_formulas,
  // strings_to_urls 필드가 없다. worksheet_write_string은 문자열을 수식으로
  // 해석하지 않고 그대로 문자열 셀로 저장한다.
  lxw_workbook* wb = workbook_new_opt(writePath.c_str(), &opts);
  if (wb == nullptr) {
    error = "Excel 파일을 만들 수 없음: " + path;
#ifdef _WIN32
    removeFile(writePath);
#endif
    return false;
  }
  std::vector<std::string> mods;
  for (const ModuleInfo& m : book.modules) { mods.push_back(m.name); }
  std::vector<std::string> names = makePortsSheetNames(mods);
  lxw_error err = LXW_NO_ERROR;
  for (size_t i = 0; i < book.modules.size(); ++i) {
    err = writePortsSheet(wb, names[i], book.modules[i]);
    if (err != LXW_NO_ERROR) { break; }
  }
  if (err == LXW_NO_ERROR) { err = writeDetailsSheet(wb, book); }
  if (err == LXW_NO_ERROR) { err = writeReportSheet(wb, book); }
  if (err == LXW_NO_ERROR) { err = writeChangesSheet(wb, book); }
  lxw_error closeErr = workbook_close(wb);
  if (err != LXW_NO_ERROR || closeErr != LXW_NO_ERROR) {
    int code = static_cast<int>(err != LXW_NO_ERROR ? err : closeErr);
    error = "Excel 셀 저장 실패(코드 " + std::to_string(code) +
            "): " + path;
#ifdef _WIN32
    removeFile(writePath);
#endif
    return false;
  }
#ifdef _WIN32
  if (!moveReplace(writePath, path, error)) {
    removeFile(writePath);
    return false;
  }
#endif
  return true;
}
}  // namespace vpe
#else
namespace vpe {
bool writeExcelWorkbook(const std::string& path, const ExcelBook& book,
                        std::string& error) {
  (void)path;
  (void)book;
  error = "libxlsxwriter가 연결되지 않았습니다";
  return false;
}
}  // namespace vpe
#endif
