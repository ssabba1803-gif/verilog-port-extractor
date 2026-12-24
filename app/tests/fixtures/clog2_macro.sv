`define DEPTH 16
module clog2_macro #(
  parameter WIDTH = `DEPTH
) (
  input  logic [$clog2(WIDTH)-1:0] ptr,  // pointer
  output logic [WIDTH-1:0]         word
);
endmodule
