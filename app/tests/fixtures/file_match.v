module helper (input h, output k);
  assign k = h;
endmodule

module file_match (input a, output y);
  wire w;
  helper u0 (.h(a), .k(w));
  assign y = w;
endmodule
