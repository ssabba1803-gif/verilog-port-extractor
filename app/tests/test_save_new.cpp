#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include "file_guard/BackupPlanner.h"
#include "file_guard/FileGuard.h"
#include "file_guard/TextFile.h"
#include "pipeline/ExtractPipeline.h"
#include "pipeline/PipelineCommit.h"

using namespace vpe;
using namespace vpe::pipeline;
namespace fs = std::filesystem;

namespace {
fs::path freshDir(const std::string& name) {
  fs::path dir = fs::temp_directory_path() / name;
  fs::remove_all(dir);
  fs::create_directories(dir);
  return dir;
}

bool hasTempLeftover(const fs::path& dir) {
  for (const auto& e : fs::directory_iterator(dir)) {
    if (e.path().filename().string().find(".tmp_") != std::string::npos) {
      return true;
    }
  }
  return false;
}

std::string readText(const std::string& path) {
  std::string out;
  readAllBytes(path, out);
  return out;
}
}  // namespace

TEST(SaveGuard, TxtFailureDeletesNewExcel) {
  fs::path dir = freshDir("vpe_save_new_fail");
  std::string d = dir.string();
  std::string t = (dir / "top_ports_report.txt").string();
  writeAllBytes(t, "oldt");
  OutputPlan xp = planOutput(d, "top_ports", ".xlsx", false, false, "S3");
  OutputPlan tp = planOutput(d, "top_ports_report", ".txt", true, false,
                             "S3");
  writeAllBytes(xp.tempPath, "newx");
  std::string err;
  EXPECT_FALSE(commitPairOutputs(xp, tp, err));
  EXPECT_FALSE(fileExists(xp.finalPath));
  EXPECT_EQ(readText(t), "oldt");
  EXPECT_NE(err.find("새 파일 삭제됨"), std::string::npos);
  EXPECT_FALSE(hasTempLeftover(dir));
  fs::remove_all(dir);
}

TEST(SaveGuard, WritePairFailureKeepsExistingAndCleansTemp) {
#ifndef VPE_HAS_XLSXWRITER
  fs::path dir = freshDir("vpe_save_pair_fail");
  std::string input = (dir / "top.v").string();
  writeAllBytes(input, "module top (input a, output y);\nendmodule\n");
  std::string x = (dir / "top_ports.xlsx").string();
  std::string t = (dir / "top_ports_report.txt").string();
  writeAllBytes(x, "keepx");
  writeAllBytes(t, "keept");
  ExtractConfig cfg;
  cfg.inputFiles = {input};
  ExtractResult res;
  res.inputFile = input;
  res.status = "ok";
  std::string err;
  EXPECT_FALSE(saveExtractOutputs(cfg, res, "S4", err));
  EXPECT_NE(err.find("임시 파일 정리됨"), std::string::npos);
  EXPECT_FALSE(res.saved);
  EXPECT_EQ(readText(x), "keepx");
  EXPECT_EQ(readText(t), "keept");
  EXPECT_FALSE(hasTempLeftover(dir));
  fs::remove_all(dir);
#else
  GTEST_SKIP() << "xlsxwriter 연결 빌드에서는 실패 주입 불가";
#endif
}
