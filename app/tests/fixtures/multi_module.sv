module sub_a (input logic x, output logic y);
  assign y = x;
endmodule

module multi_top (input logic clk, input logic d, output logic q);
  sub_a u0 (.x(d), .y(q));
endmodule
