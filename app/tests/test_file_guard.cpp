#include <gtest/gtest.h>
#include <filesystem>
#include "file_guard/BackupPlanner.h"
#include "file_guard/FileGuard.h"
#include "file_guard/FileHash.h"
#include "file_guard/TextFile.h"
#include "file_guard/TempPaths.h"
#include "file_guard/TimeStamp.h"

using namespace vpe;
namespace fs = std::filesystem;

TEST(BackupPlanner, BackupAndLockedFallback) {
  auto p1 = planOutput("/out", "foo_ports", ".xlsx", false, false,
                       "20261224_101500");
  EXPECT_EQ(p1.finalPath, "/out/foo_ports.xlsx");
  EXPECT_TRUE(p1.backupPath.empty());
  EXPECT_NE(p1.tempPath.find(".tmp_"), std::string::npos);
  auto p2 = planOutput("/out", "foo_ports", ".xlsx", true, false,
                       "20261224_101500");
  EXPECT_EQ(p2.finalPath, "/out/foo_ports.xlsx");
  EXPECT_EQ(p2.backupPath, "/out/foo_ports_backup_20261224_101500.xlsx");
  auto p3 = planOutput("/out", "foo_ports", ".xlsx", true, true,
                       "20261224_101500");
  EXPECT_EQ(p3.finalPath, "/out/foo_ports_20261224_101500.xlsx");
  EXPECT_TRUE(p3.backupPath.empty());
  EXPECT_TRUE(p3.usesTimestampedName);
}

TEST(BackupPlanner, ExistingNamesGetSafeSuffixes) {
  fs::path dir = fs::temp_directory_path() / "vpe_plan_collision";
  fs::remove_all(dir);
  fs::create_directories(dir);
  std::string d = dir.string();
  writeAllBytes((dir / "foo_backup_S.xlsx").string(), "old");
  writeAllBytes((dir / "foo.tmp_S.xlsx").string(), "temp");
  auto p = planOutput(d, "foo", ".xlsx", true, false, "S");
  EXPECT_NE(p.backupPath, (dir / "foo_backup_S.xlsx").string());
  EXPECT_NE(p.tempPath, (dir / "foo.tmp_S.xlsx").string());
  fs::remove_all(dir);
}

TEST(FileHash, StableHex) {
  EXPECT_EQ(hashBytes("abc"), hashBytes("abc"));
  EXPECT_NE(hashBytes("abc"), hashBytes("abd"));
  EXPECT_EQ(hashBytes("abc").size(), 16u);
}

TEST(FileGuard, MoveReplaceAndTempBase) {
  fs::path dir = fs::temp_directory_path() / "vpe_guard_test";
  fs::remove_all(dir);
  fs::create_directories(dir);
  std::string a = (dir / "a.txt").string();
  std::string b = (dir / "b.txt").string();
  ASSERT_TRUE(writeAllBytes(a, "v1"));
  ASSERT_TRUE(writeAllBytes(b, "v0"));
  std::string err;
  EXPECT_TRUE(moveReplace(a, b, err));
  std::string text;
  ASSERT_TRUE(readAllBytes(b, text));
  EXPECT_EQ(text, "v1");
  EXPECT_FALSE(fileExists(a));
  EXPECT_FALSE(tempBaseDir().empty());
  std::string base = (dir / "uniq").string();
  std::string d1 = makeUniqueTempDir(base);
  std::string d2 = makeUniqueTempDir(base);
  EXPECT_FALSE(d1.empty());
  EXPECT_FALSE(d2.empty());
  EXPECT_NE(d1, d2);
  EXPECT_TRUE(fs::is_directory(d1));
  EXPECT_TRUE(fs::is_directory(d2));
  fs::remove_all(dir);
}
