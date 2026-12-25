#include <gtest/gtest.h>
#include "exporter/DiffEngine.h"

using namespace vpe;

namespace {
PortInfo mkPort(const std::string& name, const std::string& dir, int width,
                const std::string& comment) {
  PortInfo p;
  p.moduleName = "top";
  p.name = name;
  p.direction = dir;
  p.bitDepth = width;
  p.widthKnown = true;
  p.parseStatus = "ok";
  p.comment = comment;
  p.sourceFile = "top.sv";
  p.sourceLine = 1;
  return p;
}
}  // namespace

TEST(DiffEngine, AddedRemovedAndKeptDescription) {
  std::vector<PreviousPort> prev = {
      {"top", "Ports", "input", "8", "din", "my custom", "old comment"},
      {"top", "Ports", "input", "8", "keep", "same", "same"},
      {"top", "Ports", "output", "4", "removed", "gone desc", "gone"}};
  ModuleInfo m;
  m.name = "top";
  m.ports = {mkPort("din", "input", 8, "new comment"),
             mkPort("keep", "input", 8, "new comment2"),
             mkPort("added", "output", 1, "add desc")};
  DiffOutput out = diffAgainstPrevious(prev, {m});
  bool hasAdded = false;
  bool hasRemoved = false;
  for (const ChangeEntry& e : out.changes) {
    if (e.kind == ChangeKind::Added && e.portName == "added") {
      hasAdded = true;
    }
    if (e.kind == ChangeKind::Removed && e.portName == "removed") {
      hasRemoved = true;
      EXPECT_EQ(e.removedDescription, "gone desc");
    }
  }
  EXPECT_TRUE(hasAdded);
  EXPECT_TRUE(hasRemoved);
  EXPECT_EQ(out.keptDescriptions.count(portKey("top", "din")), 1u);
  EXPECT_EQ(out.keptDescriptions.count(portKey("top", "keep")), 0u);
  std::vector<ModuleInfo> mods = {m};
  applyKeptDescriptions(mods, out.keptDescriptions);
  EXPECT_EQ(mods[0].ports[0].comment, "my custom");
  EXPECT_EQ(mods[0].ports[1].comment, "new comment2");
}

TEST(DiffEngine, DirectionAndWidthChange) {
  std::vector<PreviousPort> prev = {
      {"top", "Ports", "input", "8", "bus", "", ""}};
  ModuleInfo m;
  m.name = "top";
  m.ports = {mkPort("bus", "output", 4, "")};
  DiffOutput out = diffAgainstPrevious(prev, {m});
  ASSERT_EQ(out.changes.size(), 2u);
  EXPECT_EQ(out.changes[0].kind, ChangeKind::DirectionChanged);
  EXPECT_EQ(out.changes[1].kind, ChangeKind::WidthChanged);
  EXPECT_EQ(out.changes[1].before, "8");
  EXPECT_EQ(out.changes[1].after, "4");
}

TEST(DiffEngine, ExactModuleRowWinsOverWildcardRow) {
  std::vector<PreviousPort> prev = {
      {"", "Ports", "inout", "2", "bus", "", ""},
      {"top", "Ports", "input", "8", "bus", "", ""}};
  ModuleInfo m;
  m.name = "top";
  m.ports = {mkPort("bus", "output", 4, "")};
  DiffOutput out = diffAgainstPrevious(prev, {m});
  ASSERT_EQ(out.changes.size(), 2u);
  EXPECT_EQ(out.changes[0].before, "input");
  EXPECT_EQ(out.changes[1].before, "8");
  // 모듈이 일치하는 행이 없을 때만 이름만 같은 행(wildcard)을 쓴다.
  ModuleInfo other;
  other.name = "other";
  other.ports = {mkPort("bus", "output", 4, "")};
  DiffOutput out2 = diffAgainstPrevious(prev, {other});
  ASSERT_EQ(out2.changes.size(), 2u);
  EXPECT_EQ(out2.changes[0].before, "inout");
  EXPECT_EQ(out2.changes[1].before, "2");
}
