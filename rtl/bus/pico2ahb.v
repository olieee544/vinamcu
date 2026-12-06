// PicoRV32 native memory interface -> AHB-Lite master (single outstanding transfer)
module pico2ahb (
  input  wire        clk, rst_n,
  // PicoRV32 native
  input  wire        mem_valid,
  input  wire        mem_instr,
  output reg         mem_ready,
  input  wire [31:0] mem_addr,
  input  wire [31:0] mem_wdata,
  input  wire [3:0]  mem_wstrb,
  output reg  [31:0] mem_rdata,
  // AHB-Lite master
  output reg  [31:0] HADDR,
  output reg  [1:0]  HTRANS,
  output reg         HWRITE,
  output reg  [2:0]  HSIZE,
  output reg  [3:0]  HPROT,
  output reg  [31:0] HWDATA,
  input  wire [31:0] HRDATA,
  input  wire        HREADY,
  input  wire        HRESP
);
  localparam S_IDLE = 2'd0, S_ADDR = 2'd1, S_DATA = 2'd2;
  reg [1:0] st;

  // byte offset / size from write strobes (reads are always word)
  reg [1:0] ofs; reg [2:0] sz;
  always @(*) begin
    case (mem_wstrb)
      4'b0001: begin ofs = 2'd0; sz = 3'd0; end
      4'b0010: begin ofs = 2'd1; sz = 3'd0; end
      4'b0100: begin ofs = 2'd2; sz = 3'd0; end
      4'b1000: begin ofs = 2'd3; sz = 3'd0; end
      4'b0011: begin ofs = 2'd0; sz = 3'd1; end
      4'b1100: begin ofs = 2'd2; sz = 3'd1; end
      default: begin ofs = 2'd0; sz = 3'd2; end
    endcase
  end

  always @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      st <= S_IDLE; mem_ready <= 1'b0; mem_rdata <= 32'h0;
      HADDR <= 32'h0; HTRANS <= 2'b00; HWRITE <= 1'b0; HSIZE <= 3'd2;
      HPROT <= 4'b0011; HWDATA <= 32'h0;
    end else begin
      mem_ready <= 1'b0;
      case (st)
        S_IDLE: if (mem_valid && !mem_ready) begin
          HADDR  <= {mem_addr[31:2], ofs};
          HTRANS <= 2'b10;                    // NONSEQ
          HWRITE <= |mem_wstrb;
          HSIZE  <= sz;
          HPROT  <= {2'b00, 1'b1, ~mem_instr}; // privileged, data/opcode
          st     <= S_ADDR;
        end
        S_ADDR: if (HREADY) begin             // address phase accepted
          HTRANS <= 2'b00;
          HWDATA <= mem_wdata;
          st     <= S_DATA;
        end
        S_DATA: if (HREADY) begin             // data phase done
          mem_rdata <= HRDATA;
          mem_ready <= 1'b1;
          st        <= S_IDLE;
        end
        default: st <= S_IDLE;
      endcase
    end
  end
endmodule
