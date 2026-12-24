// 1995 style non-ANSI port list
module basic1995 (clk, rst_n, data_in, data_out, valid);
  input clk;            // system clock
  input rst_n;
  input [7:0] data_in;  // parallel input byte
  output [7:0] data_out;
  output valid;
  reg [7:0] data_out;
endmodule
