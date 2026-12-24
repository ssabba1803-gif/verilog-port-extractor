package pkt_pkg;
  typedef struct packed {
    logic [7:0] addr;
    logic [7:0] data;
  } hdr_t;
  typedef enum logic [1:0] { IDLE, RUN, DONE } state_t;
endpackage

module sv_types import pkt_pkg::*; (
  input  logic        clk,
  input  hdr_t        hdr,     // packet header
  input  state_t      state,   // fsm state
  output logic [15:0] cnt
);
endmodule
