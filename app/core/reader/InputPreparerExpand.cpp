#include "InputPreparer.h"
#include <filesystem>
#include <string>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"
#include "FileListParser.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
bool endsWithF(const std::string& path) {
  // Windows 대소문자 구분 없이 .f / .F 파일 목록을 모두 인식한다.
  std::string ext = pathFromUtf8(path).extension().string();
  return ext == ".f" || ext == ".F";
}

void addError(PreparedInputs& p, const std::string& file,
              const std::string& msg) {
  Diagnostic d;
  d.severity = Severity::Error;
  d.stage = "읽기";
  d.file = file;
  d.message = msg;
  p.diagnostics.push_back(d);
  p.ok = false;
}

void storeSource(PreparedInputs& p, const std::string& origPath) {
  SourceText st = readSourceText(origPath);
  if (!st.ok) {
    addError(p, origPath, st.error);
    return;
  }
  size_t idx = p.sources.size();
  fs::path srcPath = pathFromUtf8(origPath);
  fs::path copy = pathFromUtf8(p.tempDir) / "utf8" /
                  (std::to_string(idx) + "_" +
                   pathToUtf8(srcPath.filename()));
  if (!writeAllBytes(copy.string(), st.text)) {
    addError(p, origPath, "UTF-8 임시 파일을 쓰지 못함");
    return;
  }
  p.utf8Files.push_back(copy.string());
  p.utf8ToOriginal[copy.string()] = origPath;
  p.sources.push_back(st);
}

void mergeList(PreparedInputs& p, const std::string& listPath,
               int depth) {
  if (depth > 8) {
    addError(p, listPath, ".f 파일 중첩이 너무 깊음");
    return;
  }
  SourceText st = readSourceText(listPath);
  if (!st.ok) {
    addError(p, listPath, st.error);
    return;
  }
  FileListResult fl = parseFileList(listPath, st.text);
  for (const auto& kv : fl.defines) { p.defines[kv.first] = kv.second; }
  for (const auto& d : fl.includeDirs) { p.includeDirs.push_back(d); }
  for (const auto& f : fl.files) { expandInputPath(p, f, depth + 1); }
}
}  // namespace

void expandInputPath(PreparedInputs& p, const std::string& path, int depth) {
  if (endsWithF(path)) {
    mergeList(p, path, depth);
    return;
  }
  storeSource(p, path);
}
}  // namespace vpe
