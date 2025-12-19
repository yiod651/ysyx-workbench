#ifndef __UTILS_LOG_H__
#define __UTILS_LOG_H__

#include <common.h>
#include <stdio.h>
#include <stdbool.h>

extern FILE *log_fp;

/* 注意：utils.h 里有 log_write(...) 宏，为避免宏展开，用 (log_write) 声明函数 */
void (log_write)(const char *fmt, ...);

void log_init(const char *log_file);
bool log_enable(void);
void log_close(void);

#endif
