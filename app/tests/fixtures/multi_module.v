module sub_a (input x, output y);
  assign y = x;
endmodule

module multi_top (input clk, input d, output q);
  sub_a u0 (.x(d), .y(q));
endmodule
