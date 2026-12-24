#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include "file_guard/BackupPlanner.h"
#include "file_guard/TextFile.h"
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

TEST(SaveGuard, CommitPairCreatesBackupsAndNewFiles) {
  fs::path dir = freshDir("vpe_save_ok");
  std::string d = dir.string();
  std::string x = (dir / "top_ports.xlsx").string();
  std::string t = (dir / "top_ports_report.txt").string();
  writeAllBytes(x, "oldx");
  writeAllBytes(t, "oldt");
  OutputPlan xp = planOutput(d, "top_ports", ".xlsx", true, false, "S1");
  OutputPlan tp = planOutput(d, "top_ports_report", ".txt", true, false,
                             "S1");
  writeAllBytes(xp.tempPath, "newx");
  writeAllBytes(tp.tempPath, "newt");
  std::string err;
  ASSERT_TRUE(commitPairOutputs(xp, tp, err)) << err;
  EXPECT_EQ(readText(x), "newx");
  EXPECT_EQ(readText(t), "newt");
  EXPECT_EQ(readText(xp.backupPath), "oldx");
  EXPECT_EQ(readText(tp.backupPath), "oldt");
  fs::remove_all(dir);
}

TEST(SaveGuard, TxtFailureRollsBackExcelToBackup) {
  fs::path dir = freshDir("vpe_save_txt_fail");
  std::string d = dir.string();
  std::string x = (dir / "top_ports.xlsx").string();
  std::string t = (dir / "top_ports_report.txt").string();
  writeAllBytes(x, "oldx");
  writeAllBytes(t, "oldt");
  OutputPlan xp = planOutput(d, "top_ports", ".xlsx", true, false, "S2");
  OutputPlan tp = planOutput(d, "top_ports_report", ".txt", true, false,
                             "S2");
  writeAllBytes(xp.tempPath, "newx");
  std::string err;
  EXPECT_FALSE(commitPairOutputs(xp, tp, err));
  EXPECT_EQ(readText(x), "oldx");
  EXPECT_EQ(readText(t), "oldt");
  EXPECT_NE(err.find("TXT 저장 실패"), std::string::npos);
  EXPECT_NE(err.find("Excel 롤백"), std::string::npos);
  EXPECT_NE(err.find("이전 파일 복원됨"), std::string::npos);
  EXPECT_NE(err.find("최종 상태"), std::string::npos);
  EXPECT_FALSE(hasTempLeftover(dir));
  fs::remove_all(dir);
}
