# 实验七：状态机及键盘输入（NVBoard版）

本示例在 NVBoard 中复现讲义里的“实验七”功能：用一个摩尔型 FSM 检测连续 4 个相同的输入位，同时接收 PS/2 键盘并把按键情况用数码管显示。所有模块都放在 `vsrc/exp7_top.v` 中，配套约束文件为 `constr/exp7.nxdc`。

## 连接约定
- `SW0`：FSM 的低电平复位；`SW1`：输入位 *w*。
- `BTN0`：FSM 的时钟步进，按下一次执行一次状态跳转。
- `LEDR0`：输出 `z`；`LEDR4~7`：显示 4 位状态编码；`LEDR15`：键盘 FIFO 溢出提醒。
- PS/2 键盘直接接 `PS2_CLK`/`PS2_DAT`；七段数码管 `seg0~7` 用于显示键盘信息。

数码管的显示格式如下：
- `seg0/seg1`：当前通码的扫描码（低位在 `seg0`）。
- `seg2/seg3`：扫描码转换后的 ASCII 码（未知按键则熄灭）。
- `seg4/seg5`：累计按键次数（按住不放只算一次，十六进制显示）。
- 松开按键后，最低 4 位（`seg0~seg3`）自动熄灭。

## 代码要点
- `fsm_bin` 按表格中的顺序二进制编码实现 9 个状态，输出在状态 `S4`/`S8` 时拉高，支持按键触发的单步时钟。
- `ps2_keyboard_controller` 直接复用了讲义里带 FIFO 的键盘接收器，`LEDR15` 会提示 `overflow`。
- `exp7_top` 里的 `scancode_to_ascii` 覆盖了字母和数字的扫描码映射，其他键默认清零并熄灭 ASCII 位；按键释放由 `F0` + 通码识别。

## 运行方式
确保设置好 `NVBOARD_HOME`，然后在 `nvboard/example` 目录下执行：

```bash
make TOPNAME=exp7_top NXDC_FILES=constr/exp7.nxdc run
```

键盘、开关和按键输入会在 NVBoard 窗口中实时可视化，方便对照讲义调试 FSM 与键盘显示逻辑。
