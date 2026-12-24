#include <gtest/gtest.h>
#include <filesystem>
#include "fake_frontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
const char* kSrc =
    "module top (a, y);\n"
    "  input a;\n"
    "  output y;\n"
    "endmodule\n"
    "module sub (d, q);\n"
    "  input [WIDTH-1:0] d;\n"
    "  output [WIDTH-1:0] q;\n"
    "endmodule\n";

std::string topChildSource(const std::string& name) {
  return testutil::writeTempFile("vpe_pipe_children", name, kSrc);
}

testutil::FakeFrontend makeFrontend() {
  testutil::FakeFrontend fe;
  fe.result.ok = true;
  RawModule& top = testutil::addModule(fe.result, "top", 1, false);
  top.ports.push_back(testutil::mkPort("a", "input", 2));
  top.ports.push_back(testutil::mkPort("y", "output", 3));
  RawModule& sub = testutil::addModule(fe.result, "sub", 5, true);
  sub.ports.push_back(testutil::mkPort("d", "input", 6, "[WIDTH-1:0]"));
  sub.ports.push_back(testutil::mkPort("q", "output", 7, "[WIDTH-1:0]"));
  return fe;
}
}  // namespace

TEST(PipelineChildren, UnresolvedChildWidthDoesNotFailTop) {
  ExtractConfig cfg;
  cfg.inputFiles = {topChildSource("a.v")};
  testutil::FakeFrontend fe = makeFrontend();
  ExtractResult res = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_pipe_tmp").string());
  EXPECT_EQ(res.status, "ok");
  ASSERT_EQ(res.modules.size(), 1u);
  EXPECT_EQ(res.modules[0].name, "top");
  EXPECT_EQ(res.modules[0].ports.size(), 2u);
  for (const PortInfo& p : res.modules[0].ports) {
    EXPECT_NE(p.name, "d");
    EXPECT_NE(p.name, "q");
  }
  testutil::FakeFrontend fe2 = makeFrontend();
  testutil::addDiag(fe2.result, 6, "undeclared identifier 'WIDTH'");
  cfg.inputFiles = {topChildSource("b.v")};
  ExtractResult res2 = analyzeInputs(cfg, fe2,
      (fs::temp_directory_path() / "vpe_pipe_tmp").string());
  EXPECT_EQ(res2.status, "warning");
  ASSERT_EQ(res2.modules.size(), 1u);
  EXPECT_EQ(res2.modules[0].ports.size(), 2u);
}

TEST(PipelineChildren, SyntaxErrorInChildFails) {
  ExtractConfig cfg;
  cfg.inputFiles = {topChildSource("c.v")};
  testutil::FakeFrontend fe = makeFrontend();
  testutil::addDiag(fe.result, 6, "syntax error: expected ';'");
  ExtractResult res = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_pipe_tmp").string());
  EXPECT_EQ(res.status, "error");
  EXPECT_TRUE(res.modules.empty());
}

TEST(PipelineChildren, HierarchyErrorInChildFails) {
  ExtractConfig cfg;
  cfg.inputFiles = {topChildSource("d.v")};
  testutil::FakeFrontend fe = makeFrontend();
  testutil::addDiag(fe.result, 5, "duplicate module 'sub'");
  ExtractResult res = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_pipe_tmp").string());
  EXPECT_EQ(res.status, "error");
  EXPECT_TRUE(res.modules.empty());
}
