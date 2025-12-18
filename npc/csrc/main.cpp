#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vtop.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
#include <fstream>

static constexpr uint32_t PMEM_BASE = 0x80000000;
static constexpr uint32_t PMEM_SIZE = 128 * 1024 * 1024; // 128MB，够 AM 程序
static std::vector<uint8_t> pmem;

static bool g_stop = false;
static int  g_code = -1;

// ============ DPI-C exported ============
extern "C" int pmem_read(int raddr) {
  uint32_t addr = (uint32_t)raddr;
  addr &= ~0x3u; // 总是按 4 字节对齐读

  if (addr < PMEM_BASE || addr + 4 > PMEM_BASE + pmem.size()) return 0;

  uint32_t off = addr - PMEM_BASE;
  uint32_t r = 0;
  r |= (uint32_t)pmem[off + 0] << 0;
  r |= (uint32_t)pmem[off + 1] << 8;
  r |= (uint32_t)pmem[off + 2] << 16;
  r |= (uint32_t)pmem[off + 3] << 24;
  return (int)r;
}

extern "C" void pmem_write(int waddr, int wdata, char wmask) {
  uint32_t addr = (uint32_t)waddr;
  addr &= ~0x3u; // 总是按 4 字节对齐写

  if (addr < PMEM_BASE || addr + 4 > PMEM_BASE + pmem.size()) return;

  uint32_t off = addr - PMEM_BASE;
  uint32_t data = (uint32_t)wdata;
  uint8_t  mask = (uint8_t)wmask;

  if (mask & 0x1) pmem[off + 0] = data & 0xff;
  if (mask & 0x2) pmem[off + 1] = (data >> 8) & 0xff;
  if (mask & 0x4) pmem[off + 2] = (data >> 16) & 0xff;
  if (mask & 0x8) pmem[off + 3] = (data >> 24) & 0xff;
}

extern "C" void npc_trap(int code) {
  g_stop = true;
  g_code = code;
}

// ============ load bin ============
static bool load_bin(const char* path) {
  std::ifstream ifs(path, std::ios::binary);
  if (!ifs) return false;

  std::vector<char> buf((std::istreambuf_iterator<char>(ifs)),
                         std::istreambuf_iterator<char>());

  if (buf.empty()) return false;
  if ((size_t)(PMEM_BASE + buf.size()) > (size_t)(PMEM_BASE + pmem.size())) return false;

  std::memcpy(pmem.data(), buf.data(), buf.size()); // 放到 PMEM_BASE 起始
  return true;
}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);

  pmem.resize(PMEM_SIZE, 0);

  // 若给了 bin 路径就加载，否则塞一个最小程序：
  // addi x1,x0,4; jalr x0,0(x1); ebreak
  if (argc >= 2) {
    if (!load_bin(argv[1])) {
      printf("Failed to load bin: %s\n", argv[1]);
      return 1;
    }
    printf("Loaded image: %s\n", argv[1]);
  } else {
    auto w32 = [&](uint32_t addr, uint32_t data) {
      pmem_write((int)addr, (int)data, 0x0f);
    };
    w32(PMEM_BASE + 0x0, 0x00400093); // addi x1,x0,4
    w32(PMEM_BASE + 0x4, 0x00008067); // jalr x0,0(x1)
    w32(PMEM_BASE + 0x8, 0x00100073); // ebreak
    printf("No image given, using built-in tiny program.\n");
  }

  Vtop* top = new Vtop;

  // wave
  Verilated::traceEverOn(true);
  VerilatedVcdC* tfp = new VerilatedVcdC;
  top->trace(tfp, 99);
  tfp->open("wave.vcd");

  vluint64_t t = 0;

  // reset
  top->rst = 1;
  for (int i = 0; i < 5; i++) {
    top->clk = 0; top->eval(); tfp->dump(t++);
    top->clk = 1; top->eval(); tfp->dump(t++);
  }
  top->rst = 0;

  // run
  const int MAX_CYC = 2000000;
  for (int cyc = 0; cyc < MAX_CYC && !g_stop; cyc++) {
    top->clk = 0; top->eval(); tfp->dump(t++);
    top->clk = 1; top->eval(); tfp->dump(t++);
  }

  tfp->close();
  delete tfp;
  delete top;

  if (g_stop) {
    if (g_code == 0) {
      printf("HIT GOOD TRAP (code=%d)\n", g_code);
      return 0;
    } else {
      printf("HIT BAD TRAP (code=%d)\n", g_code);
      return 1;
    }
  } else {
    printf("TIMEOUT (no ebreak)\n");
    return 2;
  }
}


