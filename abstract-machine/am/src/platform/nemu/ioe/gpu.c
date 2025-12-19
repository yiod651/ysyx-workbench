#include <am.h>
#include <nemu.h>
#include <string.h>
#include <stdint.h>

#ifndef VGACTL_ADDR
#define VGACTL_ADDR 0xa0000100u
#endif

#ifndef FB_ADDR
#define FB_ADDR 0xa1000000u
#endif

#define SYNC_ADDR (VGACTL_ADDR + 4)

static int screen_w = 0;
static int screen_h = 0;

static inline void gpu_update_screen_size(void) {
  uint32_t wh = inl(VGACTL_ADDR);
  screen_w = (int)(wh & 0xffff);
  screen_h = (int)((wh >> 16) & 0xffff);
}

void __am_gpu_init() {
  // 缓存一次屏幕尺寸
  gpu_update_screen_size();

  // ---- IOE(3) 讲义里的测试代码（做完 IOE(4) 后要删掉/注释掉）----
  // int w = screen_w, h = screen_h;
  // uint32_t *fb = (uint32_t *)(uintptr_t)FB_ADDR;
  // for (int i = 0; i < w * h; i ++) fb[i] = (uint32_t)i;
  // outl(SYNC_ADDR, 1);
}

void __am_gpu_config(AM_GPU_CONFIG_T *cfg) {
  if (screen_w == 0 || screen_h == 0) {
    gpu_update_screen_size();
  }
  *cfg = (AM_GPU_CONFIG_T) {
    .present = true,
    .has_accel = false,
    .width  = screen_w,
    .height = screen_h,
    .vmemsz = (uint32_t)(screen_w * screen_h * 4)
  };
}

void __am_gpu_fbdraw(AM_GPU_FBDRAW_T *ctl) {
  if (screen_w == 0 || screen_h == 0) {
    gpu_update_screen_size();
  }

  int x = ctl->x;
  int y = ctl->y;
  int w = ctl->w;
  int h = ctl->h;

  if (w <= 0 || h <= 0) {
    if (ctl->sync) outl(SYNC_ADDR, 1);
    return;
  }

  // 原始像素行宽（用于寻址 pixels）
  int src_w = ctl->w;

  uint32_t *fb = (uint32_t *)(uintptr_t)FB_ADDR;
  uint32_t *pixels = (uint32_t *)(uintptr_t)ctl->pixels;

  // 裁剪：左/上越界要移动 pixels 指针
  if (x < 0) { pixels += -x; w += x; x = 0; }
  if (y < 0) { pixels += (-y) * src_w; h += y; y = 0; }

  // 右/下越界裁掉即可
  if (x + w > screen_w) w = screen_w - x;
  if (y + h > screen_h) h = screen_h - y;

  if (w <= 0 || h <= 0) {
    if (ctl->sync) outl(SYNC_ADDR, 1);
    return;
  }

  // 按行拷贝到 framebuffer，颜色格式 00RRGGBB 直接写
  for (int j = 0; j < h; j++) {
    memcpy(&fb[(y + j) * screen_w + x], &pixels[j * src_w], (size_t)w * 4);
  }

  if (ctl->sync) {
    outl(SYNC_ADDR, 1);
  }
}

void __am_gpu_status(AM_GPU_STATUS_T *status) {
  status->ready = true;
}

