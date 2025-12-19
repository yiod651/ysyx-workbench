#include <am.h>
#include <klib.h>
#include <klib-macros.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

static inline void out_ch(char **buf, size_t *left, int *cnt, char c) {
  if (buf && *buf) {
    if (*left > 1) { **buf = c; (*buf)++; (*left)--; }
  } else {
    putch(c);
  }
  (*cnt)++;
}

static void out_str(char **buf, size_t *left, int *cnt, const char *s) {
  if (s == NULL) s = "(null)";
  while (*s) out_ch(buf, left, cnt, *s++);
}

// ✅ 改动点1：把 uint32_t 升级成 uintptr_t（兼容 32/64 位）
static void out_uint(char **buf, size_t *left, int *cnt, uintptr_t v,
                     int base, int width, char pad, int lower) {
  char tmp[32];
  int n = 0;
  const char *digits = lower ? "0123456789abcdef" : "0123456789ABCDEF";

  if (base < 2) base = 10;

  if (v == 0) tmp[n++] = '0';
  else {
    while (v) {
      tmp[n++] = digits[v % (uintptr_t)base];
      v /= (uintptr_t)base;
    }
  }

  // 反向补齐宽度（等价于左侧补 pad）
  while (n < width) tmp[n++] = pad;

  while (n--) out_ch(buf, left, cnt, tmp[n]);
}

// ✅ 改动点2：int 的绝对值也用 uintptr_t 走，避免 INT_MIN UB
static void out_int(char **buf, size_t *left, int *cnt, int32_t v,
                    int width, char pad) {
  if (v < 0) {
    out_ch(buf, left, cnt, '-');
    // 避免 INT_MIN 溢出：转成 int64 再取反
    uintptr_t uv = (uintptr_t)(-(int64_t)v);
    out_uint(buf, left, cnt, uv, 10, width, pad, 1);
  } else {
    out_uint(buf, left, cnt, (uintptr_t)v, 10, width, pad, 1);
  }
}

static int kvsnprintf(char *out, size_t n, const char *fmt, va_list ap, int to_buf) {
  char *p = out;
  size_t left = n;
  int cnt = 0;

  char **bufp = to_buf ? &p : NULL;
  size_t *leftp = to_buf ? &left : NULL;

  for (; *fmt; fmt++) {
    if (*fmt != '%') { out_ch(bufp, leftp, &cnt, *fmt); continue; }

    fmt++; if (*fmt == '\0') break;

    // 解析 %08x 这种：pad 与 width
    char pad = ' ';
    int width = 0;
    if (*fmt == '0') { pad = '0'; fmt++; }
    while (*fmt >= '0' && *fmt <= '9') { width = width * 10 + (*fmt - '0'); fmt++; }

    switch (*fmt) {
      case '%': out_ch(bufp, leftp, &cnt, '%'); break;
      case 'c': out_ch(bufp, leftp, &cnt, (char)va_arg(ap, int)); break;
      case 's': out_str(bufp, leftp, &cnt, va_arg(ap, const char *)); break;

      case 'd': out_int(bufp, leftp, &cnt, va_arg(ap, int32_t), width, pad); break;

      case 'u': out_uint(bufp, leftp, &cnt,
                         (uintptr_t)va_arg(ap, uint32_t), 10, width, pad, 1); break;

      case 'x': out_uint(bufp, leftp, &cnt,
                         (uintptr_t)va_arg(ap, uint32_t), 16, width, pad, 1); break;

      case 'p': {
        // ✅ 改动点3：%p 用 uintptr_t 完整打印，不截断
        uintptr_t v = (uintptr_t)va_arg(ap, void *);
        out_str(bufp, leftp, &cnt, "0x");
        int w = (int)(sizeof(uintptr_t) * 2); // 32位=8，64位=16
        out_uint(bufp, leftp, &cnt, v, 16, w, '0', 1);
        break;
      }

      default:
        // 不认识就原样输出，方便定位
        out_ch(bufp, leftp, &cnt, '%');
        out_ch(bufp, leftp, &cnt, *fmt);
        break;
    }
  }

  if (to_buf && n > 0) {
    if (left > 0) *p = '\0';
    else out[n - 1] = '\0';
  }
  return cnt;
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  return kvsnprintf(out, n, fmt, ap, 1);
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int ret = vsnprintf(out, n, fmt, ap);
  va_end(ap);
  return ret;
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  return kvsnprintf(out, (size_t)-1, fmt, ap, 1);
}

int sprintf(char *out, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int ret = vsprintf(out, fmt, ap);
  va_end(ap);
  return ret;
}

static int vprintf_impl(const char *fmt, va_list ap) {
  return kvsnprintf(NULL, 0, fmt, ap, 0);   // 走 putch()
}

int printf(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int ret = vprintf_impl(fmt, ap);
  va_end(ap);
  return ret;
}

#endif


