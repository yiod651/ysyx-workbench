#ifndef __UTILS_DTRACE_H__
#define __UTILS_DTRACE_H__

#include <common.h>

void dtrace_io(paddr_t addr, int len, bool is_write, word_t data, const char *devname);

#endif
