module top (
  input  wire clk,
  input  wire rst
);

  // ========= DPI-C memory =========
  import "DPI-C" function int  pmem_read (input int raddr);
  import "DPI-C" function void pmem_write(input int waddr, input int wdata, input byte wmask);
  import "DPI-C" function void npc_trap  (input int code);

  // ========= PC / RF =========
  reg [31:0] pc_r;
  reg [31:0] rf[0:31];   // 你也可以只做 0..15，但 32 个更省事

  // ========= Fetch =========
  // DPI 要求：按 4 字节对齐读 4 字节
  wire [31:0] inst = pmem_read(pc_r);

  // ========= Decode fields =========
  wire [6:0] opcode = inst[6:0];
  wire [2:0] funct3 = inst[14:12];
  wire [6:0] funct7 = inst[31:25];
  wire [4:0] rd     = inst[11:7];
  wire [4:0] rs1    = inst[19:15];
  wire [4:0] rs2    = inst[24:20];

  wire [31:0] rs1_val = (rs1 == 0) ? 32'b0 : rf[rs1];
  wire [31:0] rs2_val = (rs2 == 0) ? 32'b0 : rf[rs2];

  // immediates
  wire [31:0] imm_i = {{20{inst[31]}}, inst[31:20]};
  wire [31:0] imm_u = {inst[31:12], 12'b0};
  wire [31:0] imm_s = {{20{inst[31]}}, inst[31:25], inst[11:7]};

  // ========= Default control =========
  reg [31:0] dnpc;
  reg        wen;
  reg [4:0]  waddr;
  reg [31:0] wdata;

  // ========= LSU helpers =========
  reg [31:0] addr;
  reg [31:0] aligned;
  reg [31:0] rword;
  reg [1:0]  byte_off;

  always @(*) begin
    dnpc  = pc_r + 32'd4;
    wen   = 1'b0;
    waddr = rd;
    wdata = 32'b0;

    // 访存默认
    addr     = 32'b0;
    aligned  = 32'b0;
    rword    = 32'b0;
    byte_off = 2'b0;

    // ========= ebreak (用来结束仿真) =========
    // ebreak 编码固定：0x00100073
    if (inst == 32'h0010_0073) begin
      // 约定：a0(x10) 放退出码
      npc_trap(rf[10]);
      // dnpc 无所谓
    end

    // ========= addi =========
    else if (opcode == 7'b0010011 && funct3 == 3'b000) begin
      wen   = (rd != 0);
      wdata = rs1_val + imm_i;
    end

    // ========= add =========
    else if (opcode == 7'b0110011 && funct3 == 3'b000 && funct7 == 7'b0000000) begin
      wen   = (rd != 0);
      wdata = rs1_val + rs2_val;
    end

    // ========= lui =========
    else if (opcode == 7'b0110111) begin
      wen   = (rd != 0);
      wdata = imm_u;
    end

    // ========= jalr =========
    else if (opcode == 7'b1100111 && funct3 == 3'b000) begin
      wen   = (rd != 0);
      wdata = pc_r + 32'd4;
      dnpc  = (rs1_val + imm_i) & 32'hffff_fffe;
    end

    // ========= lw =========
    else if (opcode == 7'b0000011 && funct3 == 3'b010) begin
      addr     = rs1_val + imm_i;
      aligned  = addr & 32'hffff_fffc;
      rword    = pmem_read(aligned);
      wen      = (rd != 0);
      wdata    = rword;     // lw 直接整字
    end

    // ========= lbu =========
    else if (opcode == 7'b0000011 && funct3 == 3'b100) begin
      addr     = rs1_val + imm_i;
      aligned  = addr & 32'hffff_fffc;
      byte_off = addr[1:0];
      rword    = pmem_read(aligned);
      wen      = (rd != 0);
      wdata    = (rword >> (byte_off * 8)) & 32'h0000_00ff;
    end

    // ========= sw =========
    else if (opcode == 7'b0100011 && funct3 == 3'b010) begin
      addr    = rs1_val + imm_s;
      aligned = addr & 32'hffff_fffc;
      pmem_write(aligned, rs2_val, 8'h0f); // 写 4 字节
    end

    // ========= sb =========
    else if (opcode == 7'b0100011 && funct3 == 3'b000) begin
      addr     = rs1_val + imm_s;
      aligned  = addr & 32'hffff_fffc;
      byte_off = addr[1:0];
      // 只写一个 byte：mask = 1<<byte_off，data 左移到对应 byte lane
      pmem_write(aligned, rs2_val << (byte_off * 8), (8'h01 << byte_off));
    end
  end

  integer i;
  always @(posedge clk) begin
    if (rst) begin
      pc_r <= 32'h8000_0000; // minirv-npc 约定从 0x80000000 开始
      for (i = 0; i < 32; i = i + 1) rf[i] <= 32'b0;
    end else begin
      pc_r <= dnpc;
      if (wen && (waddr != 0)) rf[waddr] <= wdata;
      rf[0] <= 32'b0;
    end
  end

endmodule


