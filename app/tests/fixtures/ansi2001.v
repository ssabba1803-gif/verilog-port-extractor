module ansi2001 #(
  parameter WIDTH = 8,
  parameter AW = $clog2(WIDTH)
) (
  input  wire             clk,
  input  wire  [WIDTH-1:0] din,   // data in
  output wire  [AW-1:0]    addr,  // address out
  inout  wire  [3:0]       io_bus,
  input  wire  [3:0]       sel,
  input  wire  a, b, c
);
endmodule
