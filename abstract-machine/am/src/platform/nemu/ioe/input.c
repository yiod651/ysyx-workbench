#include <am.h>
#include <nemu.h>

#define KBD_MMIO_ADDR 0xa0000060u

void __am_input_keybrd(AM_INPUT_KEYBRD_T *kbd) {
  // NEMU i8042 数据寄存器：32-bit
  // bit31: keydown(1按下/0释放)；低31位: keycode；无按键时 keycode=AM_KEY_NONE
  uint32_t k = inl(KBD_MMIO_ADDR);

  kbd->keydown = (k >> 31) & 1;
  kbd->keycode = k & 0x7fffffff;

  // 没有按键可读时，规范要求 keycode=AM_KEY_NONE
  if (kbd->keycode == AM_KEY_NONE) {
    kbd->keydown = 0;
  }
}

