module ifdef_test (
  input a,
`ifdef WIDE
  input [15:0] wide_only,
`else
  input [7:0]  narrow_only,
`endif
  output y
);
endmodule
