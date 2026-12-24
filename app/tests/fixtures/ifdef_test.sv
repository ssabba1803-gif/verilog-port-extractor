module ifdef_test (
  input logic a,
`ifdef WIDE
  input logic [15:0] wide_only,
`else
  input logic [7:0]  narrow_only,
`endif
  output logic y
);
endmodule
