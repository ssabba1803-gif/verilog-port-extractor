#include <gtest/gtest.h>
#include <string>
#include "parser/ExpressionEval.h"
#include "parser/WidthCalculator.h"

using namespace vpe;

namespace {
RawPort makePort(const std::string& range, const std::string& array = "",
                 const std::string& dataType = "wire",
                 int slangWidth = -1) {
  RawPort p;
  p.direction = "input";
  p.rangeText = range;
  p.arrayText = array;
  p.dataType = dataType;
  p.slangWidth = slangWidth;
  return p;
}

WidthResult calc(const std::string& range) {
  return computeWidth(makePort(range), {}, {});
}
}  // namespace

TEST(ExpressionEval, StatesAndClog2) {
  std::map<std::string, long long> vars = {{"WIDTH", 8}};
  EXPECT_EQ(evalExpr("WIDTH-1", vars).value(), 7);
  EXPECT_EQ(evalExpr("$clog2(16)", {}).value(), 4);
  EXPECT_EQ(evalExpr("(2+3)*4", {}).value(), 20);
  EXPECT_EQ(evalExpr("-$clog2(WIDTH)", vars).value(), -3);
  ExprResult un = evaluateExpr("X+1", {});
  EXPECT_EQ(un.state, ExprState::Unresolved);
  EXPECT_EQ(un.ident, "X");
  EXPECT_EQ(evaluateExpr("1/0", {}).state, ExprState::Invalid);
  EXPECT_EQ(evaluateExpr("1+", {}).state, ExprState::Invalid);
  EXPECT_EQ(evaluateExpr("1&A", {}).state, ExprState::Unsupported);
  EXPECT_EQ(evaluateExpr("9223372036854775807+1", {}).state,
            ExprState::Invalid);
  EXPECT_EQ(evaluateExpr("99999999999999999999", {}).state,
            ExprState::Invalid);
}

TEST(WidthCalculator, NumericSingleBitAndConstants) {
  EXPECT_EQ(calc("").widthText, "1");
  EXPECT_EQ(calc("[0:0]").widthText, "1");
  EXPECT_EQ(calc("[7:0]").widthText, "8");
  EXPECT_EQ(calc("[15:8]").widthText, "8");
  EXPECT_EQ(calc("[0:7]").widthText, "8");
  auto param = computeWidth(makePort("[WIDTH-1:0]"), {{"WIDTH", 16}}, {});
  EXPECT_EQ(param.widthText, "16");
  EXPECT_EQ(param.state, WidthState::Resolved);
  auto def = computeWidth(makePort("[$clog2(DEPTH)-1:0]"), {},
                          {{"DEPTH", 16}});
  EXPECT_EQ(def.widthText, "4");
  auto intType = makePort("", "", "integer");
  EXPECT_EQ(computeWidth(intType, {}, {}).widthText, "32");
}

TEST(WidthCalculator, PreservesOriginalExpression) {
  auto b = calc("[datawith-1:0]");
  EXPECT_EQ(b.state, WidthState::Unresolved);
  EXPECT_EQ(b.widthText, "datawith");
  auto c = calc("[WIDTH+OFFSET-1:0]");
  EXPECT_EQ(c.widthText, "WIDTH+OFFSET");
  auto d = calc("[datawith*2-1:0]");
  EXPECT_EQ(d.widthText, "datawith*2");
  auto e = calc("[7:UNKNOWN]");
  EXPECT_EQ(e.widthText, "UNKNOWN");
  auto f = calc("[0:WIDTH-1]");
  EXPECT_EQ(f.widthText, "WIDTH");
  // slangWidth가 있어도 미확정 식을 숫자로 대체하지 않는다.
  auto noFallback = computeWidth(
      makePort("[datawith-1:0]", "", "wire", 4), {}, {});
  EXPECT_EQ(noFallback.state, WidthState::Unresolved);
  EXPECT_EQ(noFallback.widthText, "datawith");
}

TEST(WidthCalculator, InvalidOverflowAndUnsupported) {
  auto bad1 = calc("[3:]");
  EXPECT_EQ(bad1.state, WidthState::Invalid);
  auto bad2 = calc("[0]");
  EXPECT_EQ(bad2.state, WidthState::Invalid);
  auto big = calc("[9223372036854775807:0]");
  EXPECT_EQ(big.state, WidthState::Invalid);
  auto prod = calc("[100000:0][100000:0]");
  EXPECT_EQ(prod.state, WidthState::Invalid);
  auto uns = calc("[WIDTH&1:0]");
  EXPECT_EQ(uns.state, WidthState::Unsupported);
}
