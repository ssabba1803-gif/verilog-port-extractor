#include <gtest/gtest.h>
#include <filesystem>
#include "file_guard/TextFile.h"
#include "parser/Frontend.h"
#include "pipeline/ExtractPipeline.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
class FakeFrontend : public Frontend {
 public:
  FrontendResult run(const FrontendOptions& opts) override {
    FrontendResult r;
    r.ok = true;
    r.parserVersion = "fake 1.0";
    RawModule m;
    m.name = "top";
    m.sourceFile = opts.utf8Files.empty() ? "" : opts.utf8Files[0];
    m.sourceLine = 1;
    RawPort clk;
    clk.name = "clk";
    clk.direction = "input";
    clk.dataType = "logic";
    clk.slangWidth = 1;
    clk.sourceLine = 2;
    m.ports.push_back(clk);
    RawPort d;
    d.name = "d";
    d.direction = "input";
    d.dataType = "logic";
    d.rangeText = "[WIDTH-1:0]";
    d.sourceLine = 3;
    m.ports.push_back(d);
    r.modules.push_back(m);
    return r;
  }
};

std::string writeTemp(const std::string& name, const std::string& text) {
  fs::path dir = fs::temp_directory_path() / "vpe_pipeline_test";
  fs::create_directories(dir);
  std::string path = (dir / name).string();
  writeAllBytes(path, text);
  return path;
}
}  // namespace

TEST(Pipeline, SelectsTopAndAppliesParameterOverride) {
  std::string path = writeTemp("top.sv",
      "module top (clk, d);\n  input clk; // clock\n"
      "  input [WIDTH-1:0] d;\nendmodule\n// WIDE\n");
  ExtractConfig cfg;
  cfg.inputFiles = {path};
  cfg.defines["WIDE"] = "1";
  cfg.parameterOverrides["WIDTH"] = 8;
  FakeFrontend fe;
  ExtractResult res = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_tmp").string());
  ASSERT_EQ(res.status, "ok");
  ASSERT_EQ(res.modules.size(), 1u);
  EXPECT_EQ(res.modules[0].name, "top");
  EXPECT_EQ(res.selectionReasons[0], "이름이 top");
  ASSERT_EQ(res.modules[0].ports.size(), 2u);
  EXPECT_EQ(res.modules[0].ports[0].comment, "clock");
  EXPECT_EQ(res.modules[0].ports[1].bitDepth, 8);
  EXPECT_EQ(res.recomputedValues["WIDTH"], 8);
  EXPECT_EQ(res.definesUsed.size(), 1u);
  cfg.parameterOverrides["WIDTH"] = 16;
  ExtractResult res2 = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_tmp").string());
  EXPECT_EQ(res2.modules[0].ports[1].bitDepth, 16);
}

TEST(Pipeline, MissingAndEmptyFilesAreErrors) {
  ExtractConfig cfg;
  cfg.inputFiles = {"/no/such/file.sv"};
  FakeFrontend fe;
  ExtractResult res = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_tmp").string());
  EXPECT_EQ(res.status, "error");
  std::string empty = writeTemp("empty.v", " \n\n");
  cfg.inputFiles = {empty};
  ExtractResult res2 = analyzeInputs(cfg, fe,
      (fs::temp_directory_path() / "vpe_tmp").string());
  EXPECT_EQ(res2.status, "error");
}
