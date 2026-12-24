#pragma once
#include <filesystem>
#include <string>
#include "file_guard/TextFile.h"
#include "parser/Frontend.h"

namespace testutil {
class FakeFrontend : public vpe::Frontend {
 public:
  vpe::FrontendResult result;
  vpe::FrontendResult run(const vpe::FrontendOptions& opts) override {
    vpe::FrontendResult r = result;
    for (vpe::RawModule& m : r.modules) {
      if (m.sourceFile.empty() && !opts.utf8Files.empty()) {
        m.sourceFile = opts.utf8Files[0];
      }
    }
    for (vpe::RawDiagnostic& d : r.diagnostics) {
      if (d.file.empty() && !opts.utf8Files.empty()) {
        d.file = opts.utf8Files[0];
      }
    }
    return r;
  }
};

inline std::string writeTempFile(const std::string& dirName,
                                 const std::string& name,
                                 const std::string& text) {
  std::filesystem::path dir =
      std::filesystem::temp_directory_path() / dirName;
  std::filesystem::create_directories(dir);
  std::string path = (dir / name).string();
  vpe::writeAllBytes(path, text);
  return path;
}

inline vpe::RawPort mkPort(const std::string& name, const std::string& dir,
                           int line, const std::string& range = "",
                           int slangWidth = -1) {
  vpe::RawPort p;
  p.name = name;
  p.direction = dir;
  p.dataType = "wire";
  p.rangeText = range;
  p.slangWidth = slangWidth;
  p.sourceLine = line;
  return p;
}

inline vpe::RawModule& addModule(vpe::FrontendResult& r,
                                 const std::string& name, int line,
                                 bool child) {
  vpe::RawModule m;
  m.name = name;
  m.sourceLine = line;
  m.instantiatedByOther = child;
  r.modules.push_back(m);
  return r.modules.back();
}

inline void addDiag(vpe::FrontendResult& r, int line,
                    const std::string& message) {
  vpe::RawDiagnostic d;
  d.code = "slang:1";
  d.line = line;
  d.message = message;
  r.diagnostics.push_back(d);
}
}  // namespace testutil
