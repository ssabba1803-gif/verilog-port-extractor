#include <gtest/gtest.h>
#include <string>
#include "parser/VerilogPreflight.h"

using namespace vpe;

TEST(VerilogPreflight, AllowsInternalArraysAndWordSelect) {
  const std::string src =
      "module top (input [7:0] a, output reg [3:0] y);\n"
      "  reg [7:0] m [0:1][0:1];\n"
      "  wire [7:0] mem [0:3];\n"
      "  assign y = mem[a][7:0];\n"
      "endmodule\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
  const auto nonAnsi = checkVerilogSource(
      "module top (a);\n  input [3:0][7:0] a;\nendmodule\n");
  EXPECT_FALSE(nonAnsi.empty());
}

TEST(VerilogPreflight, PortNamesAreCaseSensitive) {
  const std::string src =
      "module top (\n"
      "  input [7:0] INT,\n"
      "  output Priority,\n"
      "  input do,\n"
      "  output ref,\n"
      "  input sequence\n"
      ");\n"
      "endmodule\n";
  EXPECT_TRUE(checkVerilogSource(src).empty());
  EXPECT_FALSE(checkVerilogSource(
      "module top (ref [7:0] d);\nendmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module top (input a);\n  initial begin\n"
      "    do begin end while (a);\n  end\nendmodule\n").empty());
}

TEST(VerilogPreflight, SvKeywordWithPackedRangeIsRejected) {
  const auto logicRange = checkVerilogSource(
      "module top (input logic [7:0] a);\nendmodule\n");
  EXPECT_FALSE(logicRange.empty());
  EXPECT_NE(logicRange[0].message.find("logic"), std::string::npos);
  EXPECT_FALSE(checkVerilogSource(
      "module top (output bit [3:0] y);\nendmodule\n").empty());
  EXPECT_FALSE(checkVerilogSource(
      "module top (input a);\n  logic [7:0] q;\nendmodule\n").empty());
  // 이름 자리( , ; )= )의 단어는 Verilog-2005 식별자로 허용한다.
  EXPECT_TRUE(checkVerilogSource(
      "module top (input logic, output wire [7:0] q);\nendmodule\n").empty());
  EXPECT_TRUE(checkVerilogSource(
      "module top (input a);\n  wire bit = a;\nendmodule\n").empty());
}
