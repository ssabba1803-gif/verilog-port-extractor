module multidim (
  input  logic [3:0][7:0] d,        // 4x8 packed
  input  logic [7:0]      e [0:3],  // unpacked array
  output logic [15:8]     upper
);
endmodule
