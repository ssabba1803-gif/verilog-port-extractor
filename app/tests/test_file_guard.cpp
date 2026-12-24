#include <gtest/gtest.h>
#include <filesystem>
#include "file_guard/BackupPlanner.h"
#include "file_guard/CheckedGuard.h"
#include "file_guard/FileGuard.h"
#include "file_guard/FileHash.h"
#include "file_guard/TextFile.h"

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

TEST(FileHash, StableHex) {
  EXPECT_EQ(hashBytes("abc"), hashBytes("abc"));
  EXPECT_NE(hashBytes("abc"), hashBytes("abd"));
  EXPECT_EQ(hashBytes("abc").size(), 16u);
}

TEST(CheckedGuard, SnapshotAndCheckedFallback) {
  fs::path dir = fs::temp_directory_path() / "vpe_guard_test";
  fs::remove_all(dir);
  fs::create_directories(dir);
  std::string finalPath = (dir / "a_ports.xlsx").string();
  std::string tempPath = (dir / "a_ports.tmp.xlsx").string();
  ASSERT_TRUE(writeAllBytes(finalPath, "v1"));
  FileSnapshot snap = takeSnapshot(finalPath);
  ASSERT_TRUE(snap.valid);
  EXPECT_TRUE(snapshotUnchanged(snap));
  ASSERT_TRUE(writeAllBytes(tempPath, "v2"));
  std::string out;
  std::string err;
  EXPECT_TRUE(commitCheckedWrite(finalPath, tempPath, snap, "S", out, err));
  EXPECT_EQ(out, finalPath);
  ASSERT_TRUE(writeAllBytes(tempPath, "v3"));
  ASSERT_TRUE(writeAllBytes(finalPath, "user edit"));
  EXPECT_TRUE(commitCheckedWrite(finalPath, tempPath, snap, "S", out, err));
  EXPECT_NE(out, finalPath);
  EXPECT_NE(out.find("_checked"), std::string::npos);
  EXPECT_NE(planCheckedPath(finalPath, "S2").find("_checked_S2"),
            std::string::npos);
  fs::remove_all(dir);
}
