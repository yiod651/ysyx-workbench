#ifndef __UTILS_IRINGBUF_H__
#define __UTILS_IRINGBUF_H__

// 简单环形缓冲区：记录最近若干条指令的logbuf字符串
void iringbuf_init(void);
void iringbuf_record(const char *logline);
void iringbuf_display(void);

#endif
