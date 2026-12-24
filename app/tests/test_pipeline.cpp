#include <gtest/gtest.h>
#include <filesystem>
#include "fake_frontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
std::string tempBase() {
  return (fs::temp_directory_path() / "vpe_pipe_tmp").string();
}
}  // namespace

TEST(Pipeline, SelectsUniqueTopAndParameterOverride) {
  std::string path = testutil::writeTempFile("vpe_pipe_a", "top.v",
      "module top (clk, d);\n  input clk; // clock\n"
      "  input [WIDTH-1:0] d;\nendmodule\n// WIDE\n");
  testutil::FakeFrontend fe;
  fe.result.ok = true;
  fe.result.parserVersion = "fake 1.0";
  RawModule& m = testutil::addModule(fe.result, "top", 1, false);
  m.ports.push_back(testutil::mkPort("clk", "input", 2));
  m.ports.push_back(testutil::mkPort("d", "input", 3, "[WIDTH-1:0]"));
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  cfg.defines["WIDE"] = "1";
  cfg.parameterOverrides["WIDTH"] = 8;
  ExtractResult res = analyzeInputs(cfg, fe, tempBase());
  ASSERT_EQ(res.status, "ok");
  ASSERT_EQ(res.modules.size(), 1u);
  EXPECT_EQ(res.modules[0].name, "top");
  EXPECT_NE(res.selectionReasons[0].find("인스턴스"), std::string::npos);
  ASSERT_EQ(res.modules[0].ports.size(), 2u);
  EXPECT_EQ(res.modules[0].ports[0].comment, "clock");
  EXPECT_EQ(res.modules[0].ports[1].bitDepth, 8);
  EXPECT_EQ(res.recomputedValues["WIDTH"], 8);
  EXPECT_EQ(res.definesUsed.size(), 1u);
  cfg.parameterOverrides["WIDTH"] = 16;
  ExtractResult res2 = analyzeInputs(cfg, fe, tempBase());
  EXPECT_EQ(res2.modules[0].ports[1].bitDepth, 16);
}

TEST(Pipeline, MultipleRootCandidatesRequireExplicitChoice) {
  std::string path = testutil::writeTempFile("vpe_pipe_b", "tie.v",
      "module a (input x, output y);\n  assign y = x;\nendmodule\n"
      "module b (input p, output q);\n  assign q = p;\nendmodule\n");
  testutil::FakeFrontend fe;
  fe.result.ok = true;
  testutil::addModule(fe.result, "a", 1, false);
  testutil::addModule(fe.result, "b", 4, false);
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  ExtractResult res = analyzeInputs(cfg, fe, tempBase());
  EXPECT_EQ(res.status, "error");
  EXPECT_TRUE(res.needsModuleChoice);
  EXPECT_EQ(res.candidateModules.size(), 2u);
  EXPECT_TRUE(res.modules.empty());
}

TEST(Pipeline, MissingAndEmptyFilesAreErrors) {
  ExtractConfig cfg;
  cfg.inputFiles = {"/no/such/file.v"};
  testutil::FakeFrontend fe;
  ExtractResult res = analyzeInputs(cfg, fe, tempBase());
  EXPECT_EQ(res.status, "error");
  std::string empty = testutil::writeTempFile("vpe_pipe_c", "empty.v",
                                               " \n\n");
  cfg.inputFiles = {empty};
  ExtractResult res2 = analyzeInputs(cfg, fe, tempBase());
  EXPECT_EQ(res2.status, "error");
}
