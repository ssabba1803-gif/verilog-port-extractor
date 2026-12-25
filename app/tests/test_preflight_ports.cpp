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
