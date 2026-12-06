// AHB-Lite read-only slave for the embedded flash macro (behavioural model in simulation).
// 1 wait state per read. Writes -> 2-cycle ERROR response.
module ahb_flash #(parameter INIT_FILE = "fw/firmware.hex") (
  input  wire        HCLK, HRESETn,
  input  wire        HSEL, HREADY,
  input  wire [31:0] HADDR,
  input  wire [1:0]  HTRANS,
  input  wire        HWRITE,
  output wire [31:0] HRDATA,
  output reg         HREADYOUT,
  output reg         HRESP
);
  wire act = HSEL & HREADY & HTRANS[1];
  reg [1:0] st;  // 0 idle, 1 read wait, 2 error 2nd cycle
  always @(posedge HCLK or negedge HRESETn)
    if (!HRESETn) begin st <= 2'd0; HREADYOUT <= 1'b1; HRESP <= 1'b0; end
    else case (st)
      2'd0: begin
        HRESP <= 1'b0; HREADYOUT <= 1'b1;
        if (act) begin
          HREADYOUT <= 1'b0;
          if (HWRITE) begin HRESP <= 1'b1; st <= 2'd2; end
          else st <= 2'd1;
        end
      end
      2'd1: begin HREADYOUT <= 1'b1; st <= 2'd0; end
      2'd2: begin HREADYOUT <= 1'b1; HRESP <= 1'b1; st <= 2'd0; end
      default: st <= 2'd0;
    endcase

  flash_rom_4096x32 #(.INIT_FILE(INIT_FILE)) u_arr (
    .CLK(HCLK), .CEN(~(act & ~HWRITE)), .A(HADDR[13:2]), .Q(HRDATA));
endmodule
