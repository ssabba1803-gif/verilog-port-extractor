#include <gtest/gtest.h>
#include "exporter/ClipboardEncoder.h"
#include "exporter/FormulaGuard.h"
#include "exporter/ReportBuilder.h"
#include "exporter/SheetNames.h"
#include "validator/DiagnosticMapper.h"

using namespace vpe;

TEST(SheetNames, SingleMultipleAndTruncation) {
  auto one = makePortsSheetNames({"top"});
  ASSERT_EQ(one.size(), 1u);
  EXPECT_EQ(one[0], "Ports");
  std::string longName(40, 'x');
  auto many = makePortsSheetNames({longName, longName, "a/b:c"});
  ASSERT_EQ(many.size(), 3u);
  EXPECT_LE(many[0].size(), 31u);
  EXPECT_NE(many[0], many[1]);
  EXPECT_EQ(many[2], "Ports_a_b_c");
  EXPECT_EQ(outputBaseName("/work/korean/모듈_top.sv"), "모듈_top_ports");
}

TEST(FormulaGuard, PrefixesRiskyStarts) {
  EXPECT_EQ(guardFormula("=SUM(A1)"), "'=SUM(A1)");
  EXPECT_EQ(guardFormula("+cmd"), "'+cmd");
  EXPECT_EQ(guardFormula("-3"), "'-3");
  EXPECT_EQ(guardFormula("@x"), "'@x");
  EXPECT_EQ(guardFormula("  @x"), "  '@x");
  EXPECT_EQ(guardFormula("plain text"), "plain text");
}

TEST(ClipboardEncoder, TsvHeaderSelectionAndGuard) {
  ModuleInfo m;
  m.name = "top";
  PortInfo p1;
  p1.direction = "input";
  p1.name = "clk";
  p1.bitDepth = 1;
  p1.widthKnown = true;
  PortInfo p2;
  p2.direction = "output";
  p2.name = "y";
  p2.widthKnown = false;
  p2.parseStatus = "unknown";
  m.ports = {p1, p2};
  std::string all = encodePortsTsv(m, {}, true);
  EXPECT_NE(all.find("Direction\tBit Depth\tSignal Name\n"),
            std::string::npos);
  EXPECT_EQ(all.find("Description"), std::string::npos);
  EXPECT_NE(all.find("input\t1\tclk\n"), std::string::npos);
  EXPECT_NE(all.find("output\tunknown\ty\n"), std::string::npos);
  std::string only = encodePortsTsv(m, {1}, false);
  EXPECT_EQ(only.find("clk"), std::string::npos);
  EXPECT_NE(only.find("output\tunknown\ty"), std::string::npos);
  p1.name = "=evil";
  std::string guarded = encodePortsTsv(m, {0}, false);
  EXPECT_NE(guarded.find("'=evil"), std::string::npos);
}

TEST(ReportBuilder, RowsIncludeCoreItems) {
  ExtractResult res;
  res.inputFile = "/work/top.sv";
  res.status = "warning";
  ModuleInfo m;
  m.name = "top";
  m.selectionReason = "이름이 top";
  m.sourceFile = "/work/top.sv";
  PortInfo p;
  p.name = "clk";
  p.direction = "input";
  p.bitDepth = 1;
  p.widthKnown = true;
  m.ports = {p};
  res.modules = {m};
  res.definesUsed = {"WIDE=1"};
  res.parserVersion = "slang";
  res.diagnostics.push_back(makeDiag(Severity::Warning, "검증", "top.sv",
      1, 0, "w", "h"));
  res.llmResults.push_back({"top", LlmStatus::Passed, {}, {}, "ok", "m"});
  ExtractConfig cfg;
  auto rows = buildReportRows(res, cfg, "2026-12-24 16:00:00");
  std::string flat;
  for (const ReportRow& r : rows) { flat += r.item + "=" + r.value + "\n"; }
  EXPECT_NE(flat.find("원본 파일=/work/top.sv"), std::string::npos);
  EXPECT_NE(flat.find("포트 수=1"), std::string::npos);
  EXPECT_NE(flat.find("사용한 define=WIDE=1"), std::string::npos);
  EXPECT_NE(flat.find("LLM top=일치"), std::string::npos);
  EXPECT_NE(flat.find("경고 수=1"), std::string::npos);
}
