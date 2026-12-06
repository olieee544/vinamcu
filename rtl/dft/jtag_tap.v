// IEEE 1149.1 TAP controller (PD_AON, tck domain). Phase 2: IDCODE + BYPASS.  Phase 6B: + MBIST_CTL / MBIST_STAT hooks.
// Phase 7 extends with EXTEST/SAMPLE (BSR), IJTAG access and secure unlock.
// IR = 4 bits, Capture-IR loads 4'b0001 (LSBs "01" as required by 1149.1).
// TDO changes on the falling edge of TCK.
module jtag_tap #(parameter [31:0] IDCODE = 32'h1564_E001) (
  input  wire tck, trst_n, tms, tdi,
  output reg  tdo,
  output reg  tdo_oe,
  // Phase 6B: hooks for the MBIST test-data registers (mbist_tdr). Unused codes still behave as BYPASS.
  output wire mb_sel_ctl, mb_sel_stat, mb_cdr, mb_shdr, mb_udr,
  input  wire mb_tdo
);
  localparam TLR=4'h0, RTI=4'h1, SDR=4'h2, CDR=4'h3, SHDR=4'h4, E1DR=4'h5, PDR=4'h6, E2DR=4'h7,
             UDR=4'h8, SIR=4'h9, CIR=4'hA, SHIR=4'hB, E1IR=4'hC, PIR=4'hD, E2IR=4'hE, UIR=4'hF;
  localparam I_IDCODE = 4'b0001, I_BYPASS = 4'b1111, I_MBCTL = 4'b0010, I_MBSTAT = 4'b0011;
  reg [3:0] st, nx, ir, ir_sh;
  reg [31:0] id_sh;
  reg byp;

  always @(*) begin
    case (st)
      TLR:  nx = tms ? TLR  : RTI;   RTI:  nx = tms ? SDR  : RTI;
      SDR:  nx = tms ? SIR  : CDR;   CDR:  nx = tms ? E1DR : SHDR;
      SHDR: nx = tms ? E1DR : SHDR;  E1DR: nx = tms ? UDR  : PDR;
      PDR:  nx = tms ? E2DR : PDR;   E2DR: nx = tms ? UDR  : SHDR;
      UDR:  nx = tms ? SDR  : RTI;   SIR:  nx = tms ? TLR  : CIR;
      CIR:  nx = tms ? E1IR : SHIR;  SHIR: nx = tms ? E1IR : SHIR;
      E1IR: nx = tms ? UIR  : PIR;   PIR:  nx = tms ? E2IR : PIR;
      E2IR: nx = tms ? UIR  : SHIR;  default: nx = tms ? SDR : RTI;   // UIR
    endcase
  end

  always @(posedge tck or negedge trst_n)
    if (!trst_n) begin st <= TLR; ir <= I_IDCODE; ir_sh <= 4'b0001; id_sh <= 32'h0; byp <= 1'b0; end
    else begin
      st <= nx;
      if (st == TLR) ir <= I_IDCODE;
      if (st == CIR)  ir_sh <= 4'b0001;
      if (st == SHIR) ir_sh <= {tdi, ir_sh[3:1]};
      if (st == UIR)  ir <= ir_sh;
      if (st == CDR)  begin id_sh <= IDCODE; byp <= 1'b0; end
      if (st == SHDR) begin id_sh <= {tdi, id_sh[31:1]}; byp <= tdi; end
    end

  always @(negedge tck or negedge trst_n)
    if (!trst_n) begin tdo <= 1'b0; tdo_oe <= 1'b0; end
    else begin
      tdo_oe <= (st == SHDR) | (st == SHIR);
      tdo    <= (st == SHIR) ? ir_sh[0] : (ir == I_IDCODE) ? id_sh[0] :
                (ir == I_MBCTL || ir == I_MBSTAT) ? mb_tdo : byp;
    end

  assign mb_sel_ctl  = (ir == I_MBCTL);
  assign mb_sel_stat = (ir == I_MBSTAT);
  assign mb_cdr = (st == CDR);
  assign mb_shdr = (st == SHDR);
  assign mb_udr = (st == UDR);
endmodule
