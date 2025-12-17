// Experimental top-level for FSM and PS/2 keyboard demo on NVBoard
module exp7_top(
    input clk,
    input rst,
    input [4:0] btn,
    input [7:0] sw,
    input ps2_clk,
    input ps2_data,
    input uart_rx,
    output uart_tx,
    output [15:0] ledr,
    output VGA_CLK,
    output VGA_HSYNC,
    output VGA_VSYNC,
    output VGA_BLANK_N,
    output [7:0] VGA_R,
    output [7:0] VGA_G,
    output [7:0] VGA_B,
    output [7:0] seg0,
    output [7:0] seg1,
    output [7:0] seg2,
    output [7:0] seg3,
    output [7:0] seg4,
    output [7:0] seg5,
    output [7:0] seg6,
    output [7:0] seg7
);

// VGA/UART outputs are unused for this experiment
assign VGA_CLK = clk;
assign VGA_HSYNC = 1'b0;
assign VGA_VSYNC = 1'b0;
assign VGA_BLANK_N = 1'b0;
assign VGA_R = 8'h00;
assign VGA_G = 8'h00;
assign VGA_B = 8'h00;
assign uart_tx = 1'b1;

// Moore FSM: SW0 is active-low reset, SW1 provides input bit, BTN0 clocks the state machine
wire fsm_resetn = sw[0];
wire fsm_w = sw[1];

reg btn0_d;
always @(posedge clk) btn0_d <= btn[0];
wire fsm_tick = btn[0] & ~btn0_d;

wire [3:0] fsm_state;
wire fsm_z;
fsm_bin fsm_demo(
  .clk(clk),
  .resetn(fsm_resetn),
  .step(fsm_tick),
  .w(fsm_w),
  .state(fsm_state),
  .z(fsm_z)
);

// Keyboard controller
wire [7:0] kb_data;
wire kb_ready;
wire kb_overflow;
reg kb_nextdata_n;
ps2_keyboard_controller keyboard(
  .clk(clk),
  .clrn(~rst),
  .ps2_clk(ps2_clk),
  .ps2_data(ps2_data),
  .data(kb_data),
  .ready(kb_ready),
  .nextdata_n(kb_nextdata_n),
  .overflow(kb_overflow)
);

// Decode scan codes and maintain display state
reg [7:0] last_scan;
reg [7:0] last_ascii;
reg [7:0] press_count;
reg key_active;
reg break_pending;
reg display_valid;

wire [7:0] kb_ascii = scancode_to_ascii(kb_data);

always @(posedge clk) begin
  if (rst) begin
    kb_nextdata_n <= 1'b1;
    last_scan <= 0;
    last_ascii <= 0;
    press_count <= 0;
    key_active <= 0;
    break_pending <= 0;
    display_valid <= 0;
  end else begin
    kb_nextdata_n <= 1'b1;
    if (kb_ready) begin
      kb_nextdata_n <= 1'b0;
      if (kb_data == 8'hF0) begin
        break_pending <= 1'b1;
      end else if (break_pending) begin
        break_pending <= 1'b0;
        key_active <= 1'b0;
        display_valid <= 1'b0;
      end else begin
        // make code
        if (kb_ascii != 8'h00) begin
          if (!key_active || kb_data != last_scan) begin
            press_count <= press_count + 1'b1;
          end
          last_scan <= kb_data;
          last_ascii <= kb_ascii;
          key_active <= 1'b1;
          display_valid <= 1'b1;
        end
      end
    end
  end
end

// LED assignments: show FSM output and state bits
assign ledr[0] = fsm_z;
assign ledr[4 +: 4] = fsm_state;
assign ledr[15:8] = {kb_overflow, 7'b0};
assign ledr[3:1] = 3'b0;
assign ledr[7:5] = 3'b0;

// Seven-seg wiring
wire [7:0] segs [7:0];

function [7:0] hex_to_seg;
  input [3:0] val;
  begin
    case (val)
      4'h0: hex_to_seg = 8'b11000000;
      4'h1: hex_to_seg = 8'b11111001;
      4'h2: hex_to_seg = 8'b10100100;
      4'h3: hex_to_seg = 8'b10110000;
      4'h4: hex_to_seg = 8'b10011001;
      4'h5: hex_to_seg = 8'b10010010;
      4'h6: hex_to_seg = 8'b10000010;
      4'h7: hex_to_seg = 8'b11111000;
      4'h8: hex_to_seg = 8'b10000000;
      4'h9: hex_to_seg = 8'b10010000;
      4'hA: hex_to_seg = 8'b10001000;
      4'hB: hex_to_seg = 8'b10000011;
      4'hC: hex_to_seg = 8'b11000110;
      4'hD: hex_to_seg = 8'b10100001;
      4'hE: hex_to_seg = 8'b10000110;
      4'hF: hex_to_seg = 8'b10001110;
      default: hex_to_seg = 8'b11111111; // blank
    endcase
  end
endfunction

function [7:0] scancode_to_ascii;
  input [7:0] code;
  begin
    case (code)
      8'h1C: scancode_to_ascii = "A";
      8'h32: scancode_to_ascii = "B";
      8'h21: scancode_to_ascii = "C";
      8'h23: scancode_to_ascii = "D";
      8'h24: scancode_to_ascii = "E";
      8'h2B: scancode_to_ascii = "F";
      8'h34: scancode_to_ascii = "G";
      8'h33: scancode_to_ascii = "H";
      8'h43: scancode_to_ascii = "I";
      8'h3B: scancode_to_ascii = "J";
      8'h42: scancode_to_ascii = "K";
      8'h4B: scancode_to_ascii = "L";
      8'h3A: scancode_to_ascii = "M";
      8'h31: scancode_to_ascii = "N";
      8'h44: scancode_to_ascii = "O";
      8'h4D: scancode_to_ascii = "P";
      8'h15: scancode_to_ascii = "Q";
      8'h2D: scancode_to_ascii = "R";
      8'h1B: scancode_to_ascii = "S";
      8'h2C: scancode_to_ascii = "T";
      8'h3C: scancode_to_ascii = "U";
      8'h2A: scancode_to_ascii = "V";
      8'h1D: scancode_to_ascii = "W";
      8'h22: scancode_to_ascii = "X";
      8'h35: scancode_to_ascii = "Y";
      8'h1A: scancode_to_ascii = "Z";
      8'h16: scancode_to_ascii = "1";
      8'h1E: scancode_to_ascii = "2";
      8'h26: scancode_to_ascii = "3";
      8'h25: scancode_to_ascii = "4";
      8'h2E: scancode_to_ascii = "5";
      8'h36: scancode_to_ascii = "6";
      8'h3D: scancode_to_ascii = "7";
      8'h3E: scancode_to_ascii = "8";
      8'h46: scancode_to_ascii = "9";
      8'h45: scancode_to_ascii = "0";
      default: scancode_to_ascii = 8'h00;
    endcase
  end
endfunction

function [7:0] seg_byte;
  input valid;
  input [3:0] val;
  begin
    seg_byte = valid ? hex_to_seg(val) : 8'hff;
  end
endfunction

wire [7:0] ascii_value = last_ascii;

assign segs[0] = seg_byte(display_valid, last_scan[3:0]);
assign segs[1] = seg_byte(display_valid, last_scan[7:4]);
assign segs[2] = seg_byte(display_valid && ascii_value != 8'h00, ascii_value[3:0]);
assign segs[3] = seg_byte(display_valid && ascii_value != 8'h00, ascii_value[7:4]);
assign segs[4] = hex_to_seg(press_count[3:0]);
assign segs[5] = hex_to_seg(press_count[7:4]);
assign segs[6] = 8'hff;
assign segs[7] = 8'hff;

assign seg0 = segs[0];
assign seg1 = segs[1];
assign seg2 = segs[2];
assign seg3 = segs[3];
assign seg4 = segs[4];
assign seg5 = segs[5];
assign seg6 = segs[6];
assign seg7 = segs[7];

endmodule

// Moore FSM implementation from the lecture
module fsm_bin(
  input clk,
  input resetn,
  input step,
  input w,
  output [3:0] state,
  output z
);

localparam [3:0] S0 = 4'd0,
                 S1 = 4'd1,
                 S2 = 4'd2,
                 S3 = 4'd3,
                 S4 = 4'd4,
                 S5 = 4'd5,
                 S6 = 4'd6,
                 S7 = 4'd7,
                 S8 = 4'd8;

reg [3:0] cs;
reg [3:0] ns;

always @(*) begin
  case (cs)
    S0: ns = w ? S5 : S1;
    S1: ns = w ? S5 : S2;
    S2: ns = w ? S5 : S3;
    S3: ns = w ? S5 : S4;
    S4: ns = w ? S5 : S4;
    S5: ns = w ? S6 : S1;
    S6: ns = w ? S7 : S1;
    S7: ns = w ? S8 : S1;
    S8: ns = w ? S8 : S1;
    default: ns = S0;
  endcase
end

always @(posedge clk) begin
  if (!resetn)
    cs <= S0;
  else if (step)
    cs <= ns;
end

assign state = cs;
assign z = (cs == S4) | (cs == S8);

endmodule

// PS/2 keyboard receiver with FIFO buffering
module ps2_keyboard_controller(
    input clk,
    input clrn,
    input ps2_clk,
    input ps2_data,
    input nextdata_n,
    output [7:0] data,
    output reg ready,
    output reg overflow
);
    reg [9:0] buffer;
    reg [7:0] fifo[7:0];
    reg [2:0] w_ptr, r_ptr;
    reg [3:0] count;
    reg [2:0] ps2_clk_sync;

    always @(posedge clk) begin
        ps2_clk_sync <=  {ps2_clk_sync[1:0],ps2_clk};
    end

    wire sampling = ps2_clk_sync[2] & ~ps2_clk_sync[1];

    always @(posedge clk) begin
        if (clrn == 0) begin
            count <= 0; w_ptr <= 0; r_ptr <= 0; overflow <= 0; ready <= 0;
        end
        else begin
            if (ready) begin
                if (nextdata_n == 1'b0) begin
                    r_ptr <= r_ptr + 3'b1;
                    if (w_ptr == (r_ptr + 1'b1))
                        ready <= 1'b0;
                end
            end
            if (sampling) begin
              if (count == 4'd10) begin
                if ((buffer[0] == 0) &&
                    (ps2_data)       &&
                    (^buffer[9:1])) begin
                    fifo[w_ptr] <= buffer[8:1];
                    w_ptr <= w_ptr + 3'b1;
                    ready <= 1'b1;
                    overflow <= overflow | (r_ptr == (w_ptr + 3'b1));
                end
                count <= 0;
              end else begin
                buffer[count] <= ps2_data;
                count <= count + 3'b1;
              end
            end
        end
    end
    assign data = fifo[r_ptr];
endmodule
