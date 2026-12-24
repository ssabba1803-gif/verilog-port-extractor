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
}

TEST(ModuleSelector, FiveStepRules) {
  std::vector<ModuleCandidate> all = {
      {"top", "a.sv", 1, false}, {"sub", "a.sv", 5, false}};
  auto r1 = selectModules(all, {"sub"}, {"a"});
  ASSERT_EQ(r1.selected.size(), 1u);
  EXPECT_EQ(r1.selected[0], "sub");
  EXPECT_EQ(r1.reasons[0], "사용자 지정");
  auto r2 = selectModules(all, {}, {"a"});
  EXPECT_EQ(r2.selected[0], "top");
  std::vector<ModuleCandidate> noTop = {
      {"foo", "foo.sv", 1, false}, {"bar", "other.sv", 1, false}};
  auto r3 = selectModules(noTop, {}, {"foo"});
  EXPECT_EQ(r3.selected[0], "foo");
  EXPECT_EQ(r3.reasons[0], "파일명과 이름이 같은 모듈");
  std::vector<ModuleCandidate> tree = {
      {"leaf", "x.sv", 1, true}, {"root_only", "x.sv", 10, false}};
  auto r4 = selectModules(tree, {}, {"x"});
  EXPECT_EQ(r4.selected[0], "root_only");
  EXPECT_NE(r4.reasons[0].find("인스턴스"), std::string::npos);
  auto r5 = selectModules(noTop, {}, {"zzz"});
  EXPECT_TRUE(r5.needsUserChoice);
  EXPECT_EQ(r5.candidates.size(), 2u);
  auto r6 = selectModules(all, {"missing"}, {"a"});
  EXPECT_EQ(r6.missingRequested.size(), 1u);
}
