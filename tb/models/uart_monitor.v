// TB model (synthesizable, sys_clk oversampling): UART 8N1 receiver -> char strobe
module uart_monitor #(parameter DIV = 16) (
  input  wire clk, rst_n, rx,
  output reg  valid,
  output reg  [7:0] ch
);
  reg [15:0] cnt; reg [3:0] bitn; reg act; reg [7:0] sh; reg rx_d;
  always @(posedge clk or negedge rst_n)
    if (!rst_n) begin cnt <= 0; bitn <= 0; act <= 0; sh <= 0; valid <= 0; ch <= 0; rx_d <= 1; end
    else begin
      valid <= 1'b0; rx_d <= rx;
      if (!act) begin
        if (rx_d && !rx) begin act <= 1'b1; cnt <= DIV/2; bitn <= 0; end
      end else if (cnt == 0) begin
        cnt <= DIV - 1;
        if (bitn == 0) begin if (rx) act <= 1'b0; end
        else if (bitn <= 8) sh <= {rx, sh[7:1]};
        if (bitn == 9) begin act <= 1'b0; valid <= rx; ch <= sh; end
        bitn <= bitn + 1;
      end else cnt <= cnt - 1;
    end
endmodule
