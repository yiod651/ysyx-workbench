#include <am.h>
#include <amdev.h>
#include <nemu.h>
#include <stdint.h>

#define RTC_MMIO 0xa0000048

void __am_timer_init() {
  // NEMU 的 timer 不需要额外 init
}

static inline uint64_t nemu_uptime_us() {
  // 读 64-bit：hi/lo/hi，防止 lo 溢出导致高位变化
  uint32_t hi1 = inl(RTC_MMIO + 4);
  uint32_t lo  = inl(RTC_MMIO + 0);
  uint32_t hi2 = inl(RTC_MMIO + 4);
  if (hi1 != hi2) {
    lo  = inl(RTC_MMIO + 0);
    hi1 = hi2;
  }
  return ((uint64_t)hi1 << 32) | lo;
}

void __am_timer_uptime(AM_TIMER_UPTIME_T *uptime) {
  uptime->us = nemu_uptime_us();
}

void __am_timer_rtc(AM_TIMER_RTC_T *rtc) {
  // PA2 暂不要求真实 RTC，保持默认即可
  rtc->second = 0;
  rtc->minute = 0;
  rtc->hour   = 0;
  rtc->day    = 0;
  rtc->month  = 0;
  rtc->year   = 1900;
}

