#include <gtest/gtest.h>
#include "validator/StructureValidator.h"

using namespace vpe;

namespace {
PortInfo mkPort(const std::string& name, const std::string& dir, int width,
                bool known, const std::string& status) {
  PortInfo p;
  p.moduleName = "top";
  p.name = name;
  p.direction = dir;
  p.bitDepth = width;
  p.widthKnown = known;
  p.parseStatus = status;
  p.sourceFile = "top.sv";
  p.sourceLine = 1;
  return p;
}

int countSev(const std::vector<Diagnostic>& d, Severity s) {
  int n = 0;
  for (const Diagnostic& x : d) {
    if (x.severity == s) { ++n; }
  }
  return n;
}
}  // namespace

TEST(StructureValidator, DuplicateDirectionAndZeroWidth) {
  ModuleInfo m;
  m.name = "top";
  m.sourceFile = "top.sv";
  m.sourceLine = 1;
  m.ports = {mkPort("a", "input", 1, true, "ok"),
             mkPort("a", "output", 4, true, "ok"),
             mkPort("b", "", 1, true, "ok"),
             mkPort("c", "input", 0, true, "error")};
  auto diags = validateModules({m});
  EXPECT_EQ(countSev(diags, Severity::Error), 3);
}

TEST(StructureValidator, UnknownIsWarningAndEmptyFileIsError) {
  ModuleInfo m;
  m.name = "top";
  m.ports = {mkPort("x", "input", 0, false, "unknown")};
  auto diags = validateModules({m});
  EXPECT_EQ(countSev(diags, Severity::Warning), 1);
  std::vector<Diagnostic> fileDiags;
  validateSourceText("empty.v", " \n", fileDiags);
  ASSERT_EQ(fileDiags.size(), 1u);
  EXPECT_EQ(fileDiags[0].severity, Severity::Error);
}

TEST(StructureValidator, DuplicatePortReportedOnce) {
  ModuleInfo m;
  m.name = "top";
  m.ports = {mkPort("dup", "input", 1, true, "ok"),
             mkPort("dup", "input", 1, true, "ok"),
             mkPort("dup", "input", 1, true, "ok")};
  auto diags = validateModules({m});
  int dupCount = 0;
  for (const Diagnostic& d : diags) {
    if (d.message.find("중복 포트") != std::string::npos) { ++dupCount; }
  }
  EXPECT_EQ(dupCount, 1);
}
