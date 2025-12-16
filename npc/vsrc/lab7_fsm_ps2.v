// Lab 7: FSM and PS/2 keyboard integration example
// Combines a Moore FSM that detects four consecutive identical bits
// with a PS/2 keyboard front end that keeps a running key counter.

module fsm_bin (
  input  wire       clk,
  input  wire       rst_n,
  input  wire       in,
  output reg  [3:0] state,
  output reg        out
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

  always @(posedge clk) begin
    if (!rst_n) begin
      state <= S0;
    end else begin
      case (state)
        S0: state <= in ? S5 : S1;
        S1: state <= in ? S5 : S2;
        S2: state <= in ? S5 : S3;
        S3: state <= in ? S5 : S4;
        S4: state <= in ? S5 : S4;
        S5: state <= in ? S6 : S1;
        S6: state <= in ? S7 : S1;
        S7: state <= in ? S8 : S1;
        S8: state <= in ? S8 : S1;
        default: state <= S0;
      endcase
    end
  end

  always @(*) begin
    case (state)
      S4, S8: out = 1'b1;
      default: out = 1'b0;
    endcase
  end
endmodule

// PS/2 keyboard receiver lifted from the lab handout.
module ps2_keyboard (
  input  wire clk,
  input  wire clrn,
  input  wire ps2_clk,
  input  wire ps2_data,
  output wire [7:0] data,
  output reg  ready,
  input  wire nextdata_n,
  output reg  overflow
);
  reg [9:0] buffer;
  reg [7:0] fifo [7:0];
  reg [2:0] w_ptr, r_ptr;
  reg [3:0] count;
  reg [2:0] ps2_clk_sync;

  always @(posedge clk) begin
    ps2_clk_sync <= {ps2_clk_sync[1:0], ps2_clk};
  end

  wire sampling = ps2_clk_sync[2] & ~ps2_clk_sync[1];

  always @(posedge clk) begin
    if (clrn == 1'b0) begin
      count <= 4'd0;
      w_ptr <= 3'd0;
      r_ptr <= 3'd0;
      overflow <= 1'b0;
      ready <= 1'b0;
    end else begin
      if (ready) begin
        if (nextdata_n == 1'b0) begin
          r_ptr <= r_ptr + 3'b1;
          if (w_ptr == (r_ptr + 1'b1)) begin
            ready <= 1'b0;
          end
        end
      end
      if (sampling) begin
        if (count == 4'd10) begin
          if ((buffer[0] == 1'b0) && (ps2_data) && (^buffer[9:1])) begin
            fifo[w_ptr] <= buffer[8:1];
            w_ptr <= w_ptr + 3'b1;
            ready <= 1'b1;
            overflow <= overflow | (r_ptr == (w_ptr + 3'b1));
          end
          count <= 4'd0;
        end else begin
          buffer[count] <= ps2_data;
          count <= count + 3'b1;
        end
      end
    end
  end

  assign data = fifo[r_ptr];
endmodule

module lab7_top (
  input  wire       clk,
  input  wire       rst_n,
  input  wire       w,
  input  wire       ps2_clk,
  input  wire       ps2_data,
  output wire       fsm_out,
  output wire [3:0] fsm_state,
  output wire [7:0] scan_code,
  output wire [7:0] ascii_code,
  output wire [15:0] key_count,
  output wire       released
);
  fsm_bin u_fsm (
    .clk   (clk),
    .rst_n (rst_n),
    .in    (w),
    .state (fsm_state),
    .out   (fsm_out)
  );

  wire [7:0] kbd_data;
  wire kbd_ready;
  wire kbd_overflow;
  reg nextdata_n;
  reg ready_d;

  always @(posedge clk) begin
    if (!rst_n) begin
      ready_d <= 1'b0;
    end else begin
      ready_d <= kbd_ready;
    end
  end

  wire ready_pulse = kbd_ready & ~ready_d;

  always @(posedge clk) begin
    if (!rst_n) begin
      nextdata_n <= 1'b1;
    end else begin
      nextdata_n <= ~ready_pulse;
    end
  end

  ps2_keyboard u_kbd (
    .clk        (clk),
    .clrn       (rst_n),
    .ps2_clk    (ps2_clk),
    .ps2_data   (ps2_data),
    .data       (kbd_data),
    .ready      (kbd_ready),
    .nextdata_n (nextdata_n),
    .overflow   (kbd_overflow)
  );

  reg        break_pending;
  reg [7:0]  scan_hold;
  reg [7:0]  ascii_hold;
  reg [7:0]  last_pressed;
  reg [15:0] press_count_r;
  reg        released_r;

  function [7:0] scan_to_ascii;
    input [7:0] code;
    begin
      case (code)
        8'h1C: scan_to_ascii = "A";
        8'h32: scan_to_ascii = "B";
        8'h21: scan_to_ascii = "C";
        8'h23: scan_to_ascii = "D";
        8'h24: scan_to_ascii = "E";
        8'h2B: scan_to_ascii = "F";
        8'h34: scan_to_ascii = "G";
        8'h33: scan_to_ascii = "H";
        8'h43: scan_to_ascii = "I";
        8'h3B: scan_to_ascii = "J";
        8'h42: scan_to_ascii = "K";
        8'h4B: scan_to_ascii = "L";
        8'h3A: scan_to_ascii = "M";
        8'h31: scan_to_ascii = "N";
        8'h44: scan_to_ascii = "O";
        8'h4D: scan_to_ascii = "P";
        8'h15: scan_to_ascii = "Q";
        8'h2D: scan_to_ascii = "R";
        8'h1B: scan_to_ascii = "S";
        8'h2C: scan_to_ascii = "T";
        8'h3C: scan_to_ascii = "U";
        8'h2A: scan_to_ascii = "V";
        8'h1D: scan_to_ascii = "W";
        8'h22: scan_to_ascii = "X";
        8'h35: scan_to_ascii = "Y";
        8'h1A: scan_to_ascii = "Z";
        8'h45: scan_to_ascii = "0";
        8'h16: scan_to_ascii = "1";
        8'h1E: scan_to_ascii = "2";
        8'h26: scan_to_ascii = "3";
        8'h25: scan_to_ascii = "4";
        8'h2E: scan_to_ascii = "5";
        8'h36: scan_to_ascii = "6";
        8'h3D: scan_to_ascii = "7";
        8'h3E: scan_to_ascii = "8";
        8'h46: scan_to_ascii = "9";
        default: scan_to_ascii = 8'h00;
      endcase
    end
  endfunction

  always @(posedge clk) begin
    if (!rst_n) begin
      break_pending <= 1'b0;
      scan_hold <= 8'h00;
      ascii_hold <= 8'h00;
      last_pressed <= 8'h00;
      press_count_r <= 16'd0;
      released_r <= 1'b0;
    end else if (ready_pulse) begin
      if (break_pending) begin
        break_pending <= 1'b0;
        released_r <= 1'b1;
        scan_hold <= 8'h00;
        ascii_hold <= 8'h00;
      end else if (kbd_data == 8'hF0) begin
        break_pending <= 1'b1;
      end else begin
        break_pending <= 1'b0;
        released_r <= 1'b0;
        scan_hold <= kbd_data;
        ascii_hold <= scan_to_ascii(kbd_data);
        if (kbd_data != last_pressed) begin
          press_count_r <= press_count_r + 16'd1;
          last_pressed <= kbd_data;
        end
      end
    end
  end

  assign scan_code = scan_hold;
  assign ascii_code = ascii_hold;
  assign key_count = press_count_r;
  assign released = released_r;
endmodule
