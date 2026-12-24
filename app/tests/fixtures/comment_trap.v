module comment_trap (
  input a,   // input fake_b in comment
  output y   // string "fake_c" should not count
);
  // input fake_d;
  /* output fake_e; */
  initial $display("input fake_f");
endmodule
