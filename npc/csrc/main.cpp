#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vtop.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <fstream>

static constexpr uint32_t PMEM_BASE = 0x80000000u;
static constexpr uint32_t PMEM_SIZE = 128u * 1024u * 1024u; // 128MB
static std::vector<uint8_t> pmem;

static inline void check_addr(uint32_t addr, uint32_t len) {
  if (addr < PMEM_BASE || (addr - PMEM_BASE + len) > PMEM_SIZE) {
    fprintf(stderr, "pmem OOB: addr=0x%08x len=%u\n", addr, len);
    std::exit(1);
  }
}

static uint32_t pmem_read32(uint32_t addr_aligned) {
  addr_aligned &= ~0x3u;
  check_addr(addr_aligned, 4);
  uint32_t off = addr_aligned - PMEM_BASE;
  uint32_t r = 0;
  r |= (uint32_t)pmem[off + 0] << 0;
  r |= (uint32_t)pmem[off + 1] << 8;
  r |= (uint32_t)pmem[off + 2] << 16;
  r |= (uint32_t)pmem[off + 3] << 24;
  return r;
}

static void pmem_write32(uint32_t addr_aligned, uint32_t data, uint8_t wmask) {
  addr_aligned &= ~0x3u;
  check_addr(addr_aligned, 4);
  uint32_t off = addr_aligned - PMEM_BASE;
  for (int i = 0; i < 4; i++) {
    if (wmask & (1u << i)) {
      pmem[off + i] = (data >> (8 * i)) & 0xff;
    }
  }
}

static void load_bin(const char *path) {
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) {
    fprintf(stderr, "Cannot open bin: %s\n", path);
    std::exit(1);
  }
  std::vector<char> buf((std::istreambuf_iterator<char>(ifs)),
                        std::istreambuf_iterator<char>());
  if (buf.empty()) {
    fprintf(stderr, "Empty bin: %s\n", path);
    std::exit(1);
  }
  if (buf.size() > PMEM_SIZE) {
    fprintf(stderr, "Bin too large: %zu\n", buf.size());
    std::exit(1);
  }
  std::memcpy(pmem.data(), buf.data(), buf.size());
  fprintf(stderr, "Loaded %zu bytes into pmem @0x%08x\n", buf.size(), PMEM_BASE);
}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <program.bin>\n", argv[0]);
    return 1;
  }

  pmem.assign(PMEM_SIZE, 0);
  load_bin(argv[1]);

  Vtop* top = new Vtop;

  // wave
  Verilated::traceEverOn(true);
  VerilatedVcdC* tfp = new VerilatedVcdC;
  top->trace(tfp, 99);
  tfp->open("wave.vcd");

  vluint64_t t = 0;

  auto dump_eval = [&](vluint64_t &tt) {
    top->eval();
    tfp->dump(tt++);
  };

  // 单步：clk=0 两次 eval（第二次带 mem_rdata），clk=1 一次 eval（posedge）
  auto step_one_cycle = [&]() {
    // ---- clk=0 phase: 先给 inst，mem_rdata 先清 0
    top->clk = 0;
    top->inst = pmem_read32(top->pc);     // 取指
    top->mem_rdata = 0;
    dump_eval(t);

    // ---- 根据“第一次 clk=0 eval”得到的 mem_re/mem_we/mem_addr 做内存响应
    if (top->mem_re) {
      top->mem_rdata = pmem_read32(top->mem_addr);
    } else {
      top->mem_rdata = 0;
    }
    if (top->mem_we) {
      pmem_write32(top->mem_addr, top->mem_wdata, (uint8_t)top->mem_wmask);
    }

    // ---- clk=0 再 eval 一次，让 mem_rdata 影响到 wdata/dnpc
    dump_eval(t);

    // ---- clk=1 phase: posedge 更新 pc/rf/trap
    top->clk = 1;
    dump_eval(t);
  };


  // ========= reset =========
  top->clk = 0;
  top->rst = 1;
  top->inst = 0x00000013;   // NOP
  top->mem_rdata = 0;
  dump_eval(t);

  // reset 2 cycles：注意 reset 期间不要读 pmem（避免 pc=0 OOB）
  for (int i = 0; i < 2; i++) {
    top->clk = 0; top->inst = 0x00000013; top->mem_rdata = 0; dump_eval(t);
    top->clk = 1; top->inst = 0x00000013; top->mem_rdata = 0; dump_eval(t);
  }
  top->rst = 0;

  // ========= run =========
  const int max_cycles = 2000000;
  for (int cyc = 0; cyc < max_cycles; cyc++) {
    step_one_cycle();

    if (top->trap_valid) {
      uint32_t code = top->trap_code;
      if (code == 0) {
        printf("HIT GOOD TRAP, code=%u\n", code);
      } else {
        printf("HIT BAD TRAP, code=%u\n", code);
      }
      break;
    }
  }

  tfp->close();
  delete tfp;
  delete top;
  return 0;
}

