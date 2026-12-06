// SIMULATION-ONLY fault injection (compile with -DMBIST_FI).  NF slots, 32 bit each:
//   [0] en  [3:1] type  [4] val  [15:5] row (physical: 0..1023 main array, 1024+k spare row k)  [20:16] column
//   type 1 SAF cell(row,col)=val   2 TF-up (cell cannot rise)   3 TF-down (cell cannot fall)
//        4 column SAF: bit col of every MAIN row = val         5 row SAF: all 32 bits of row = val
// Reads see the forced value (stuck-at / column / row); transition faults act on writes (fi_tf).
function [31:0] fi_apply;
  input [31:0] w; input [10:0] r;
  integer s; reg [31:0] x; reg [31:0] sl;
  begin
    x = w;
    for (s = 0; s < NF; s = s + 1) begin
      sl = fi_bus[s*32 +: 32];
      if (sl[0]) begin
        if (sl[3:1] == 3'd1 && sl[15:5] == r) x[sl[20:16]] = sl[4];
        if (sl[3:1] == 3'd4 && r < 11'd1024)  x[sl[20:16]] = sl[4];
        if (sl[3:1] == 3'd5 && sl[15:5] == r) x = {32{sl[4]}};
      end
    end
    fi_apply = x;
  end
endfunction
function [31:0] fi_tf;
  input [31:0] oldw; input [31:0] neww; input [10:0] r;
  integer s; reg [31:0] x; reg [31:0] sl;
  begin
    x = neww;
    for (s = 0; s < NF; s = s + 1) begin
      sl = fi_bus[s*32 +: 32];
      if (sl[0] && sl[15:5] == r) begin
        if (sl[3:1] == 3'd2 && !oldw[sl[20:16]] &&  neww[sl[20:16]]) x[sl[20:16]] = 1'b0;
        if (sl[3:1] == 3'd3 &&  oldw[sl[20:16]] && !neww[sl[20:16]]) x[sl[20:16]] = 1'b1;
      end
    end
    fi_tf = x;
  end
endfunction
