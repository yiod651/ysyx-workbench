module top (
  input  wire        clk,
  input  wire        rst,

  input  wire [31:0] inst,
  output wire [31:0] pc,

  output wire [31:0] mem_addr,
  output wire [31:0] mem_wdata,
  output wire [3:0]  mem_wmask,
  output wire        mem_we,
  output wire        mem_re,
  input  wire [31:0] mem_rdata,

  output wire        trap_valid,
  output wire [31:0] trap_code
);

  reg [31:0] pc_r;
  assign pc = pc_r;

  reg [31:0] rf[0:31];

  // fields
  wire [6:0] opcode = inst[6:0];
  wire [2:0] funct3 = inst[14:12];
  wire [6:0] funct7 = inst[31:25];
  wire [4:0] rd     = inst[11:7];
  wire [4:0] rs1    = inst[19:15];
  wire [4:0] rs2    = inst[24:20];

  // immediates
  wire [31:0] imm_i = {{20{inst[31]}}, inst[31:20]};
  wire [31:0] imm_u = {inst[31:12], 12'b0};
  wire [31:0] imm_s = {{20{inst[31]}}, inst[31:25], inst[11:7]};

  wire [31:0] rs1_val = (rs1 == 0) ? 32'b0 : rf[rs1];
  wire [31:0] rs2_val = (rs2 == 0) ? 32'b0 : rf[rs2];

  // mem regs -> outputs
  reg [31:0] mem_addr_r, mem_wdata_r;
  reg [3:0]  mem_wmask_r;
  reg        mem_we_r, mem_re_r;
  assign mem_addr  = mem_addr_r;
  assign mem_wdata = mem_wdata_r;
  assign mem_wmask = mem_wmask_r;
  assign mem_we    = mem_we_r;
  assign mem_re    = mem_re_r;

  // trap regs -> outputs
  reg        trap_v_r;
  reg [31:0] trap_c_r;
  assign trap_valid = trap_v_r;
  assign trap_code  = trap_c_r;

  // writeback + next pc
  reg  [31:0] dnpc;
  reg         wen;
  reg  [4:0]  waddr;
  reg  [31:0] wdata;

  // eff addr (byte)
  wire [31:0] eff_i = rs1_val + imm_i;
  wire [31:0] eff_s = rs1_val + imm_s;
  wire [31:0] aligned_i = eff_i & 32'hffff_fffc;
  wire [31:0] aligned_s = eff_s & 32'hffff_fffc;
  wire [1:0]  ofs_i = eff_i[1:0];
  wire [1:0]  ofs_s = eff_s[1:0];

  wire is_ebreak = (inst == 32'h0010_0073); // ebreak

  always @(*) begin
    // defaults
    dnpc  = pc_r + 32'd4;
    wen   = 1'b0;
    waddr = rd;
    wdata = 32'b0;

    mem_addr_r  = 32'b0;
    mem_wdata_r = 32'b0;
    mem_wmask_r = 4'b0;
    mem_we_r    = 1'b0;
    mem_re_r    = 1'b0;

    // ===== addi =====
    if (opcode == 7'b0010011 && funct3 == 3'b000) begin
      wen   = (rd != 0);
      wdata = rs1_val + imm_i;
    end
    // ===== add =====
    else if (opcode == 7'b0110011 && funct3 == 3'b000 && funct7 == 7'b0000000) begin
      wen   = (rd != 0);
      wdata = rs1_val + rs2_val;
    end
    // ===== lui =====
    else if (opcode == 7'b0110111) begin
      wen   = (rd != 0);
      wdata = imm_u;
    end
    // ===== jalr =====
    else if (opcode == 7'b1100111 && funct3 == 3'b000) begin
      wen   = (rd != 0);
      wdata = pc_r + 32'd4;
      dnpc  = (rs1_val + imm_i) & 32'hffff_fffe;
    end
    // ===== lw =====
    else if (opcode == 7'b0000011 && funct3 == 3'b010) begin
      mem_re_r   = 1'b1;
      mem_addr_r = aligned_i;                // 32-bit bus: 对齐地址
      wen        = (rd != 0);
      // 简化：若 ofs_i!=0 实际应跨字拼接；这里先做同一字内移位
      wdata      = (mem_rdata >> (ofs_i * 8));
    end
    // ===== lbu =====
    else if (opcode == 7'b0000011 && funct3 == 3'b100) begin
      mem_re_r   = 1'b1;
      mem_addr_r = aligned_i;
      wen        = (rd != 0);
      wdata      = (mem_rdata >> (ofs_i * 8)) & 32'hff;
    end
    // ===== sw =====
    else if (opcode == 7'b0100011 && funct3 == 3'b010) begin
      mem_we_r    = 1'b1;
      mem_addr_r  = aligned_s;
      // 简化：对齐访问(ofs_s==0)最佳；这里按 ofs 做移位
      mem_wdata_r = (rs2_val << (ofs_s * 8));
      mem_wmask_r = 4'b1111;                 // 简化：仍按整字写
    end
    // ===== sb =====
    else if (opcode == 7'b0100011 && funct3 == 3'b000) begin
      mem_we_r    = 1'b1;
      mem_addr_r  = aligned_s;
      mem_wdata_r = (rs2_val & 32'hff) << (ofs_s * 8);
      mem_wmask_r = (4'b0001 << ofs_s);
    end
  end

  integer i;
  always @(posedge clk) begin
    if (rst) begin
      pc_r <= 32'h8000_0000;          // minirv-npc 约定
      for (i = 0; i < 32; i = i + 1) rf[i] <= 32'b0;
      trap_v_r <= 1'b0;
      trap_c_r <= 32'b0;
    end else begin
      if (is_ebreak) begin
        trap_v_r <= 1'b1;
        trap_c_r <= rf[10];           // a0(x10) 作为退出码
        pc_r     <= pc_r;             // 停住
      end else begin
        pc_r <= dnpc;
        if (wen) rf[waddr] <= wdata;
        rf[0] <= 32'b0;
      end
    end
  end

endmodule


