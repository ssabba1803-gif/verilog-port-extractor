module ansi2001 #(
  parameter WIDTH = 8,
  parameter AW = $clog2(WIDTH)
) (
  input  logic             clk,
  input  logic [WIDTH-1:0] din,   // data in
  output logic [AW-1:0]    addr,  // address out
  inout  wire  [3:0]       io_bus,
  input  logic [3:0]       sel,
  input  a, b, c
);
endmodule
