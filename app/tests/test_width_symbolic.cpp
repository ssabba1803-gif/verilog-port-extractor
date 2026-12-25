#include <gtest/gtest.h>
#include <string>
#include "parser/ExpressionEval.h"
#include "parser/WidthCalculator.h"

using namespace vpe;

namespace {
RawPort makeRangePort(const std::string& range) {
  RawPort p;
  p.direction = "input";
  p.rangeText = range;
  p.dataType = "wire";
  return p;
}
}  // namespace

TEST(WidthReason, UnresolvedReasonNamesMissingIdentifier) {
  WidthResult lo = computeWidth(makeRangePort("[7:UNKNOWN]"), {}, {});
  EXPECT_EQ(lo.state, WidthState::Unresolved);
  EXPECT_EQ(lo.widthText, "UNKNOWN");
  EXPECT_NE(lo.reason.find("UNKNOWN"), std::string::npos);
  WidthResult hi = computeWidth(makeRangePort("[WIDTH:0]"), {}, {});
  EXPECT_EQ(hi.state, WidthState::Unresolved);
  EXPECT_NE(hi.reason.find("WIDTH"), std::string::npos);
  WidthResult both = computeWidth(makeRangePort("[A:B]"), {}, {});
  EXPECT_EQ(both.state, WidthState::Unresolved);
  EXPECT_FALSE(both.reason.empty());
}

TEST(WidthReason, SymbolicFormsKeepExpression) {
  WidthResult n1 = computeWidth(makeRangePort("[N:0]"), {}, {});
  EXPECT_EQ(n1.widthText, "N+1");
  WidthResult n2 = computeWidth(makeRangePort("[0:N]"), {}, {});
  EXPECT_EQ(n2.widthText, "N+1");
  WidthResult lsb = computeWidth(makeRangePort("[WIDTH:4]"), {}, {});
  EXPECT_EQ(lsb.widthText, "WIDTH-3");
  WidthResult cast = computeWidth(makeRangePort("[8'd7:0]"), {}, {});
  EXPECT_EQ(cast.state, WidthState::Unsupported);
  EXPECT_EQ(cast.widthText, "[8'd7:0]");
  WidthResult binary = computeWidth(makeRangePort("[WIDTH&1:0]"), {}, {});
  EXPECT_EQ(binary.state, WidthState::Unsupported);
  EXPECT_EQ(binary.widthText, "[WIDTH&1:0]");
}

TEST(ExpressionEval, DeepNestingIsUnsupportedNotCrash) {
  const std::string deep(400, '(');
  const std::string close(400, ')');
  EXPECT_EQ(evaluateExpr(deep + "1" + close, {}).state,
            ExprState::Unsupported);
  std::string signs(1000, '-');
  EXPECT_EQ(evaluateExpr(signs + "1", {}).state, ExprState::Unsupported);
  EXPECT_EQ(evalExpr("((1+2)*(3+4))", {}).value(), 21);
  EXPECT_EQ(evalExpr("--5", {}).value(), 5);
  EXPECT_EQ(evalExpr("-+-5", {}).value(), 5);
}
