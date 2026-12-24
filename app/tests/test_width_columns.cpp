#include <gtest/gtest.h>
#include <string>
#include "exporter/ClipboardEncoder.h"
#include "exporter/PortsTable.h"
#include "parser/PortExtractor.h"

using namespace vpe;

namespace {
RawPort mkPort(const std::string& name, const std::string& range, int line) {
  RawPort p;
  p.name = name;
  p.direction = "input";
  p.rangeText = range;
  p.dataType = "wire";
  p.sourceLine = line;
  return p;
}
}  // namespace

TEST(WidthColumns, ComplexTopKeepsThreeColumns) {
  RawModule raw;
  raw.name = "top";
  raw.sourceFile = "top.v";
  raw.sourceLine = 1;
  raw.ports = {
      mkPort("data_a", "[7:0]", 2),
      mkPort("data_b", "[datawith-1:0]", 3),
      mkPort("data_c", "[WIDTH+OFFSET-1:0]", 4),
      mkPort("data_d", "[datawith*2-1:0]", 5),
      mkPort("data_e", "[7:UNKNOWN]", 6)};
  std::string src =
      "module top (\n"
      "  input [7:0] data_a,\n"
      "  input [datawith-1:0] data_b,\n"
      "  input [WIDTH+OFFSET-1:0] data_c,\n"
      "  input [datawith*2-1:0] data_d,\n"
      "  input [7:UNKNOWN] data_e\n"
      ");\nendmodule\n";
  ModuleInfo info = extractModulePorts(raw, src, {}, {}, "테스트");
  ASSERT_EQ(info.ports.size(), 5u);
  auto rows = buildPortsRows(info);
  ASSERT_EQ(rows.size(), 5u);
  EXPECT_EQ(rows[0].bitDepth, "8");
  EXPECT_EQ(rows[1].bitDepth, "datawith");
  EXPECT_EQ(rows[2].bitDepth, "WIDTH+OFFSET");
  EXPECT_EQ(rows[3].bitDepth, "datawith*2");
  EXPECT_EQ(rows[4].bitDepth, "UNKNOWN");
  // 3열 구조 유지: 별도 미확정 상태 열 없음
  std::string tsv = encodePortsTsv(info, {}, true);
  EXPECT_NE(tsv.find("Direction\tBit Depth\tSignal Name\n"),
            std::string::npos);
  EXPECT_NE(tsv.find("input\tdatawith\tdata_b\n"), std::string::npos);
  EXPECT_EQ(tsv.find("Unresolved"), std::string::npos);
  EXPECT_EQ(tsv.find("Status"), std::string::npos);
  auto details = buildDetailsRows({info});
  ASSERT_EQ(details.size(), 5u);
  EXPECT_EQ(details[2].bitDepth, "WIDTH+OFFSET");
  EXPECT_EQ(details[2].parseStatus, "unknown");
  EXPECT_EQ(info.ports[1].widthState, WidthState::Unresolved);
}
