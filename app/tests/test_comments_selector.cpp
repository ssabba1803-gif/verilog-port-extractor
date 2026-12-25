#include <gtest/gtest.h>
#include "parser/CommentMatcher.h"
#include "parser/ModuleFinder.h"
#include "parser/ModuleSelector.h"
#include "parser/SourceSanitizer.h"

using namespace vpe;

TEST(Sanitizer, IgnoresFakeModulesInCommentsAndStrings) {
  std::string src = "module a; // module fake1\n"
                    "/* module fake2 */\n"
                    "initial $display(\"module fake3\");\n"
                    "endmodule\n";
  auto decls = findModuleDeclarations(sanitizeSource(src));
  ASSERT_EQ(decls.size(), 1u);
  EXPECT_EQ(decls[0].name, "a");
  EXPECT_EQ(decls[0].line, 1);
}

TEST(CommentMatcher, TrailingLeadingAndBlock) {
  std::string text = "// line one\n// line two\ninput clk;\n"
                     "output [7:0] d; // byte data\n"
                     "/* block note */\ninput en;\n";
  EXPECT_EQ(commentForLine(text, 3), "line one line two");
  EXPECT_EQ(commentForLine(text, 4), "byte data");
  EXPECT_EQ(commentForLine(text, 6), "block note");
  EXPECT_EQ(findLineCommentColumn("\"a // b\""), std::string::npos);
  EXPECT_EQ(findLineCommentColumn("a // b"), 2u);
  EXPECT_EQ(findLineCommentColumn("a /* x // y */"), std::string::npos);
  EXPECT_EQ(findLineCommentColumn("a /* x */ // y"), 10u);
}

TEST(CommentMatcher, BlockAfterCodeAndInlineBlock) {
  std::string text = "wire x;\n"
                     "foo(); /* note for a */\n"
                     "input a;\n"
                     "input b; /* inline */ // tail\n"
                     "/* first\n"
                     "   second */\n"
                     "input c;\n";
  EXPECT_EQ(commentForLine(text, 3), "note for a");
  EXPECT_EQ(commentForLine(text, 4), "tail");
  EXPECT_EQ(commentForLine(text, 7), "first second");
  EXPECT_EQ(trailingComment("input d; /* x // y */\n", 1), "");
}

TEST(ModuleSelector, UniqueTopAndExplicitChoiceOnly) {
  std::vector<ModuleCandidate> tree = {
      {"top", "a.v", 1, false}, {"sub", "a.v", 5, true}};
  auto r1 = selectModules(tree, {});
  ASSERT_EQ(r1.selected.size(), 1u);
  EXPECT_EQ(r1.selected[0], "top");
  EXPECT_NE(r1.reasons[0].find("인스턴스"), std::string::npos);
  auto r2 = selectModules(tree, {"sub"});
  ASSERT_EQ(r2.selected.size(), 1u);
  EXPECT_EQ(r2.selected[0], "sub");
  EXPECT_EQ(r2.reasons[0], "사용자 지정");
  // 후보가 여럿이면 이름이 top이어도 임의 선택하지 않는다.
  std::vector<ModuleCandidate> tie = {
      {"foo", "foo.v", 1, false}, {"top", "x.v", 1, false}};
  auto amb = selectModules(tie, {});
  EXPECT_TRUE(amb.needsUserChoice);
  EXPECT_TRUE(amb.selected.empty());
  EXPECT_EQ(amb.candidates.size(), 2u);
  EXPECT_FALSE(amb.error.empty());
  std::vector<ModuleCandidate> cyc = {
      {"a", "x.v", 1, true}, {"b", "x.v", 9, true}};
  auto none = selectModules(cyc, {});
  EXPECT_TRUE(none.noCandidate);
  EXPECT_TRUE(none.selected.empty());
  EXPECT_FALSE(none.error.empty());
  auto miss = selectModules(tree, {"missing"});
  EXPECT_EQ(miss.missingRequested.size(), 1u);
  EXPECT_TRUE(miss.selected.empty());
}
