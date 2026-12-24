#include "InputPreparer.h"
#include <cctype>
#include <filesystem>
#include <string>
#include "../file_guard/PathUtil.h"
#include "../file_guard/TextFile.h"
#include "../file_guard/TimeStamp.h"

namespace vpe {
namespace fs = std::filesystem;
namespace {
void addErr(PreparedInputs& p, const std::string& file,
            const std::string& msg) {
  Diagnostic d;
  d.severity = Severity::Error;
  d.stage = "읽기";
  d.file = file;
  d.message = msg;
  p.diagnostics.push_back(d);
  p.ok = false;
}
std::string lowerExt(const std::string& path) {
  std::string ext = pathFromUtf8(path).extension().string();
  for (char& c : ext) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return ext;
}
bool needsUtf8Copy(EncodingKind kind) {
  return kind == EncodingKind::Cp949 || kind == EncodingKind::Utf8Bom;
}
}  // namespace

void cleanupPrepared(const PreparedInputs& prep) {
  if (prep.tempDir.empty()) { return; }
  std::error_code ec;
  fs::remove_all(pathFromUtf8(prep.tempDir), ec);
}
PreparedInputs prepareInputs(const ExtractConfig& cfg,
                             const std::string& tempRoot) {
  PreparedInputs p;
  p.defines = cfg.defines;
  // 단일 Verilog(.v) 파일만 허용한다.
  if (cfg.inputFiles.empty()) {
    addErr(p, "", "Verilog 파일(.v) 하나를 선택하세요");
    return p;
  }
  if (cfg.inputFiles.size() != 1) {
    addErr(p, cfg.inputFiles[0], "단일 Verilog 파일(.v) 하나만 지정하세요");
    return p;
  }
  const std::string& input = cfg.inputFiles[0];
  const std::string ext = lowerExt(input);
  if (ext != ".v") {
    addErr(p, input, "Verilog(.v) 단일 파일만 지원합니다 (확장자: " +
           (ext.empty() ? std::string("(없음)") : ext) + ")");
    return p;
  }
  SourceText st = readSourceText(input);
  if (!st.ok) {
    addErr(p, input, st.error);
    return p;
  }
  p.sources.push_back(st);
  // 이미 UTF-8(BOM 없음)이면 임시 변환 파일/폴더를 만들지 않는다.
  if (!needsUtf8Copy(st.encoding)) {
    p.utf8Files.push_back(input);
    p.utf8ToOriginal[input] = input;
    return p;
  }
  if (p.tempDir.empty()) { p.tempDir = makeUniqueTempDir(tempRoot); }
  if (p.tempDir.empty()) {
    addErr(p, input, "임시 작업 폴더 생성 실패");
    return p;
  }
  const fs::path copy = pathFromUtf8(p.tempDir) / "utf8" /
      pathFromUtf8("0_" + pathToUtf8(pathFromUtf8(input).filename()));
  const std::string copyPath = pathToUtf8(copy);
  if (!writeAllBytes(copyPath, st.text)) {
    addErr(p, input, "UTF-8 임시 파일을 쓰지 못함");
    return p;
  }
  p.utf8Files.push_back(copyPath);
  p.utf8ToOriginal[copyPath] = input;
  return p;
}
}  // namespace vpe
