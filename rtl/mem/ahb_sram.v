// AHB-Lite slave for a single-port 1024x32 SRAM macro with byte write mask.
//  - write: address phase captured, macro written in the data phase (HWDATA valid)
//  - read : macro read at the end of the address phase, Q valid in the data phase (0 wait)
//  - read immediately after write (port collision): write wins, read deferred 1 cycle
//    (HREADYOUT=0 for one cycle). PicoRV32 bridge never pipelines, but other masters may.
module ahb_sram (
  input  wire        HCLK, HRESETn,
  input  wire        HSEL, HREADY,
  input  wire [31:0] HADDR,
  input  wire [1:0]  HTRANS,
  input  wire        HWRITE,
  input  wire [2:0]  HSIZE,
  input  wire [31:0] HWDATA,
  output wire [31:0] HRDATA,
  output wire        HREADYOUT,
  output wire        HRESP
);
  wire       act  = HSEL & HREADY & HTRANS[1];
  wire [9:0] aidx = HADDR[11:2];

  reg [3:0] be;
  always @(*) begin
    case (HSIZE)
      3'd0:    be = 4'b0001 << HADDR[1:0];
      3'd1:    be = HADDR[1] ? 4'b1100 : 4'b0011;
      default: be = 4'b1111;
    endcase
  end

  reg       wr_pend, rd_defer;
  reg [9:0] wr_addr, rd_addr;
  reg [3:0] wr_be;
  wire      rd_now = act & ~HWRITE & ~wr_pend;     // read issued in its address phase
  wire      coll   = act & ~HWRITE &  wr_pend;     // collides with pending write

  always @(posedge HCLK or negedge HRESETn)
    if (!HRESETn) begin
      wr_pend <= 1'b0; wr_addr <= 10'd0; wr_be <= 4'h0; rd_defer <= 1'b0; rd_addr <= 10'd0;
    end else begin
      wr_pend  <= act & HWRITE;
      if (act & HWRITE) begin wr_addr <= aidx; wr_be <= be; end
      rd_defer <= coll;
      if (coll) rd_addr <= aidx;
    end

  wire        m_cen = ~(wr_pend | rd_now | rd_defer);
  wire [3:0]  m_wen = wr_pend ? ~wr_be : 4'hF;
  wire [9:0]  m_a   = wr_pend ? wr_addr : rd_defer ? rd_addr : aidx;

  sram_sp_1024x32 u_mem (.CLK(HCLK), .CEN(m_cen), .WEN(m_wen), .A(m_a), .D(HWDATA), .Q(HRDATA));

  assign HREADYOUT = ~rd_defer;
  assign HRESP     = 1'b0;
endmodule
