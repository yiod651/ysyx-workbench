#include <utils/dtrace.h>
#include <utils/log.h>
#include <cpu/cpu.h>          // 取 cpu.pc

#ifdef CONFIG_DTRACE_COND
// 不要 include monitor/sdb/sdb.h，直接声明 expr 原型即可
// expr.c 通常实现的是：word_t expr(char *e, bool *success);
extern word_t expr(char *e, bool *success);
#endif

static inline bool dtrace_enable(void) {
#ifdef CONFIG_DTRACE
  return true;
#else
  return false;
#endif
}

static inline bool dtrace_cond_ok(void) {
#ifdef CONFIG_DTRACE_COND
  // CONFIG_DTRACE_COND 通常是一个字符串宏（如 "pc==0x8000000c"）
  const char *cond = CONFIG_DTRACE_COND;
  if (cond[0] == '\0') return true;

  bool ok = true;
  word_t v = expr((char *)cond, &ok);
  return ok && (v != 0);
#else
  return true;
#endif
}

void dtrace_io(paddr_t addr, int len, bool is_write, word_t data, const char *devname) {
  if (!dtrace_enable()) return;
  if (!dtrace_cond_ok()) return;

  log_write("[DTRACE] %c %-10s addr=%#010x len=%d data=%#010x\n",
            is_write ? 'W' : 'R',
            devname ? devname : "unknown",
            addr, len, data);
}


