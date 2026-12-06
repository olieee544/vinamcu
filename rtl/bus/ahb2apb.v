// AHB-Lite -> APB3 bridge, 16 slots of 4 KB (PADDR[15:12]). Non-pipelined.
// Unused slots: tie PREADY=1, PSLVERR=1 at top -> AHB ERROR (2-cycle).
module ahb2apb (
  input  wire          HCLK, HRESETn,
  input  wire          HSEL, HREADY,
  input  wire [31:0]   HADDR,
  input  wire [1:0]    HTRANS,
  input  wire          HWRITE,
  input  wire [31:0]   HWDATA,
  output reg  [31:0]   HRDATA,
  output reg           HREADYOUT,
  output reg           HRESP,
  output reg  [15:0]   PADDR,
  output reg           PWRITE,
  output reg  [31:0]   PWDATA,
  output reg           PENABLE,
  output wire [15:0]   PSEL,
  input  wire [511:0]  PRDATA,     // 16 x 32
  input  wire [15:0]   PREADY,
  input  wire [15:0]   PSLVERR
);
  localparam IDLE = 2'd0, SETUP = 2'd1, ACCESS = 2'd2, ERR2 = 2'd3;
  reg  [1:0]  st;
  reg         psel_r;
  wire [3:0]  idx  = PADDR[15:12];
  assign PSEL = psel_r ? (16'h0001 << idx) : 16'h0000;
  wire [31:0] prd  = PRDATA[{idx, 5'b00000} +: 32];
  wire        prdy = PREADY[idx];
  wire        perr = PSLVERR[idx];

  always @(posedge HCLK or negedge HRESETn) begin
    if (!HRESETn) begin
      st <= IDLE; psel_r <= 1'b0; PENABLE <= 1'b0; PADDR <= 16'h0; PWRITE <= 1'b0;
      PWDATA <= 32'h0; HRDATA <= 32'h0; HREADYOUT <= 1'b1; HRESP <= 1'b0;
    end else begin
      case (st)
        IDLE: begin
          HRESP <= 1'b0;
          if (HSEL && HREADY && HTRANS[1]) begin
            PADDR <= HADDR[15:0]; PWRITE <= HWRITE; HREADYOUT <= 1'b0; st <= SETUP;
          end else HREADYOUT <= 1'b1;
        end
        SETUP: begin PWDATA <= HWDATA; psel_r <= 1'b1; PENABLE <= 1'b0; st <= ACCESS; end
        ACCESS: begin
          PENABLE <= 1'b1;
          if (PENABLE && prdy) begin
            psel_r <= 1'b0; PENABLE <= 1'b0; HRDATA <= prd;
            if (perr) begin HRESP <= 1'b1; HREADYOUT <= 1'b0; st <= ERR2; end
            else      begin HREADYOUT <= 1'b1; st <= IDLE; end
          end
        end
        default: begin HRESP <= 1'b1; HREADYOUT <= 1'b1; st <= IDLE; end  // ERR2
      endcase
    end
  end
endmodule
