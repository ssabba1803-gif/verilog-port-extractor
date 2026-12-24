#include <gtest/gtest.h>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <string>
#include <vector>
#include "file_guard/TextFile.h"
#include "parser/VerilogPreflight.h"

using namespace vpe;
namespace fs = std::filesystem;

namespace {
std::string lowerAll(std::string s) {
  for (char& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}
}  // namespace

TEST(VerilogPreflight, RejectsIncludeAndSystemVerilog) {
  auto inc = checkVerilogSource("`include \"defs.v\"\nmodule top; endmodule\n");
  ASSERT_FALSE(inc.empty());
  EXPECT_NE(inc[0].message.find("include"), std::string::npos);
  EXPECT_TRUE(checkVerilogSource(
      "// `include x\nmodule top; endmodule\n").empty());
  auto kw = checkVerilogSource(
      "module top(input logic a, output y); endmodule\n");
  ASSERT_FALSE(kw.empty());
  auto ty = checkVerilogSource(
      "typedef struct packed { logic a; } t;\nmodule top; endmodule\n");
  EXPECT_GE(ty.size(), 2u);
  auto packed = checkVerilogSource(
      "module top(input [3:0][7:0] d); endmodule\n");
  EXPECT_FALSE(packed.empty());
  auto arr = checkVerilogSource(
      "module top(input [7:0] d [0:3]); endmodule\n");
  EXPECT_FALSE(arr.empty());
  auto lit = checkVerilogSource(
      "module top; assign x = '0; endmodule\n");
  EXPECT_FALSE(lit.empty());
  EXPECT_TRUE(checkVerilogSource(
      "module top (input wire [7:0] a, output reg [3:0] y);\n"
      "  wire [7:0] mem [0:3];\n  assign y = a[3:0];\nendmodule\n").empty());
}

TEST(RepoPolicy, NoRemovedRemoteReferences) {
  const std::string bad = std::string("l") + "lm";
  const std::string net = "qt6::net" + std::string("work");
  std::vector<std::string> hits;
  const fs::path root = VPE_SOURCE_DIR;
  for (const auto& entry : fs::recursive_directory_iterator(root)) {
    if (!entry.is_regular_file()) { continue; }
    const fs::path p = entry.path();
    const std::string ext = p.extension().string();
    if (ext != ".cpp" && ext != ".h" && ext != ".qml" && ext != ".txt" &&
        ext != ".md" && ext != ".json" && ext != ".py") {
      continue;
    }
    const std::string rel = fs::relative(p, root).generic_string();
    if (rel.rfind("docs/", 0) == 0 || rel.rfind(".git/", 0) == 0 ||
        rel.rfind("third_party/", 0) == 0 ||
        rel.rfind("build/", 0) == 0) {
      continue;
    }
    std::string text;
    if (!readAllBytes(p.string(), text)) { continue; }
    const std::string low = lowerAll(text);
    if (low.find(bad) != std::string::npos ||
        low.find(net) != std::string::npos) {
      hits.push_back(rel);
    }
  }
  for (const std::string& h : hits) { ADD_FAILURE() << h; }
  EXPECT_TRUE(hits.empty());
}
