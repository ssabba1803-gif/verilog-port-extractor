#include <gtest/gtest.h>
#include "parser/ExpressionEval.h"
#include "parser/WidthCalculator.h"

using namespace vpe;

namespace {
RawPort makePort(const std::string& range, const std::string& array = "",
                 const std::string& dataType = "logic",
                 int slangWidth = -1) {
  RawPort p;
  p.direction = "input";
  p.rangeText = range;
  p.arrayText = array;
  p.dataType = dataType;
  p.slangWidth = slangWidth;
  return p;
}
}  // namespace

TEST(ExpressionEval, BasicAndClog2) {
  std::map<std::string, long long> vars = {{"WIDTH", 8}};
  EXPECT_EQ(evalExpr("WIDTH-1", vars).value(), 7);
  EXPECT_EQ(evalExpr("$clog2(16)", {}).value(), 4);
  EXPECT_EQ(evalExpr("(2+3)*4", {}).value(), 20);
  EXPECT_EQ(evalExpr("-$clog2(WIDTH)", vars).value(), -3);
  EXPECT_FALSE(evalExpr("X+1", {}).has_value());
  EXPECT_FALSE(evalExpr("1/0", {}).has_value());
}

TEST(WidthCalculator, RangesAndArrays) {
  auto r1 = computeWidth(makePort("[15:8]"), {}, {});
  EXPECT_TRUE(r1.known);
  EXPECT_EQ(r1.value, 8);
  EXPECT_EQ(r1.detail, "abs(msb-lsb)+1");
  EXPECT_EQ(computeWidth(makePort("[0:7]"), {}, {}).value, 8);
  auto r3 = computeWidth(makePort("[3:0][7:0]"), {}, {});
  EXPECT_EQ(r3.value, 32);
  EXPECT_EQ(r3.detail, "차원 4×8");
  auto r4 = computeWidth(makePort("[7:0]", "[0:3]"), {}, {});
  EXPECT_EQ(r4.value, 32);
  EXPECT_EQ(r4.detail, "원소 8, 배열 4");
}

TEST(WidthCalculator, ParametersDefinesAndClog2) {
  auto p = computeWidth(makePort("[WIDTH-1:0]"), {{"WIDTH", 16}}, {});
  EXPECT_EQ(p.value, 16);
  auto o = computeWidth(makePort("[WIDTH-1:0]"), {{"WIDTH", 32}}, {});
  EXPECT_EQ(o.value, 32);
  auto c = computeWidth(makePort("[$clog2(DEPTH)-1:0]"), {},
                        {{"DEPTH", 16}});
  EXPECT_EQ(c.value, 4);
  auto bad = computeWidth(makePort("[MISSING-1:0]"), {}, {});
  EXPECT_FALSE(bad.parsed);
  EXPECT_NE(bad.unknownReason.find("MISSING"), std::string::npos);
}

TEST(WidthCalculator, ScalarStructInterfaceAndZero) {
  auto s = computeWidth(makePort("", "", "logic"), {}, {});
  EXPECT_EQ(s.value, 1);
  EXPECT_EQ(s.detail, "스칼라(범위 없음)");
  auto t = computeWidth(makePort("", "", "hdr_t", 16), {}, {});
  EXPECT_EQ(t.value, 16);
  EXPECT_EQ(t.detail, "hdr_t");
  RawPort ip = makePort("", "", "axi_bus", -1);
  ip.isInterface = true;
  ip.interfaceName = "axi_bus";
  auto i = computeWidth(ip, {}, {});
  EXPECT_FALSE(i.known);
  EXPECT_NE(i.detail.find("axi_bus"), std::string::npos);
  auto z = computeWidth(makePort("", "[0]"), {}, {});
  EXPECT_TRUE(z.parsed);
  EXPECT_FALSE(z.known);
  EXPECT_EQ(z.value, 0);
  EXPECT_EQ(computeWidth(makePort("", "", "integer"), {}, {}).value, 32);
}
