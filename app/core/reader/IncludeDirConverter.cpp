#include "IncludeDirConverter.h"
#include <filesystem>
#include "../file_guard/TextFile.h"
#include "SourceReader.h"
#include "../file_guard/PathUtil.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
bool isHdl(const fs::path& p) {
  std::string e = p.extension().string();
  return e == ".v" || e == ".sv" || e == ".vh" || e == ".svh";
}

void copyRaw(const fs::path& src, const fs::path& dst) {
  std::string bytes;
  if (!readAllBytes(pathToUtf8(src), bytes)) { return; }
  writeAllBytes(pathToUtf8(dst), bytes);
}

void addError(std::vector<Diagnostic>& diags, const std::string& file,
              const std::string& msg) {
  Diagnostic d;
  d.severity = Severity::Error;
  d.stage = "읽기";
  d.file = file;
  d.message = msg;
  diags.push_back(d);
}
}  // namespace

bool convertIncludeDir(const std::string& srcDir,
                       const std::string& dstDir,
                       std::vector<Diagnostic>& diags) {
  std::error_code ec;
  fs::path src = pathFromUtf8(srcDir);
  if (!fs::exists(src, ec)) { return true; }
  for (const auto& entry : fs::recursive_directory_iterator(src, ec)) {
    fs::path rel = fs::relative(entry.path(), src, ec);
    fs::path dst = pathFromUtf8(dstDir) / rel;
    if (entry.is_directory()) {
      fs::create_directories(dst, ec);
      continue;
    }
    if (!isHdl(entry.path())) {
      copyRaw(entry.path(), dst);
      continue;
    }
    SourceText st = readSourceText(pathToUtf8(entry.path()));
    if (!st.ok) {
      addError(diags, pathToUtf8(entry.path()), st.error);
      continue;
    }
    writeAllBytes(pathToUtf8(dst), st.text);
  }
  return true;
}
}  // namespace vpe
