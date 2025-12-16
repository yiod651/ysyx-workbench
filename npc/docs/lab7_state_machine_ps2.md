# 实验七：状态机与PS/2键盘输入（NVBoard 接入示例）

本说明整理了教材中的摩尔型状态机与 PS/2 键盘控制器代码，并给出如何用 NVBoard 做交互展示的步骤，便于在实验环境中快速复现功能。

## 设计要点

### 1. 四连同值检测状态机
- 目标：当输入 `w` 连续 4 个周期保持 0 或 1 时输出 `z=1`，允许重叠。
- `fsm_bin` 采用二进制编码的 9 个状态（A~I），复位回到 `S0`，输出只与当前状态有关，属于 **Moore 型**。 
- 在 `lab7_top` 中暴露 `fsm_state[3:0]` 和 `fsm_out`，便于用 LED 或数码管观察状态演变。

### 2. PS/2 键盘控制器
- `ps2_keyboard` 直接来自讲义的例化，用移位寄存器采样下降沿数据，并通过 8 字节 FIFO 解耦采集与消费速度。
- 在 `lab7_top` 中添加了简单的读取握手：检测 `ready` 的上升沿产生 `ready_pulse`，用 `nextdata_n` 拉低一个周期完成读取。
- 为了满足验收要求，`lab7_top` 还实现了：
  - 记住最近一次按下的扫描码 `scan_code` 与转换后的 ASCII 码 `ascii_code`（仅覆盖常用字母/数字键）。
  - 按键计数 `key_count`：长按只记一次，新按键且与上次不同才自增。
  - 接收到断码后将低位显示清零，并通过 `released` 输出提示释放事件。

### 3. NVBoard 连接思路
1. **顶层接口**：`lab7_top` 的端口即为需要绑定的信号：
   - 输入：`clk`（NVBoard 仿真时可用内部时钟）、`rst_n`、`w`、`ps2_clk`、`ps2_data`。
   - 输出：`fsm_out`、`fsm_state[3:0]`、`scan_code[7:0]`、`ascii_code[7:0]`、`key_count[15:0]`、`released`。
2. **准备配置**：创建 NVBoard 配置文件（示例见下）并执行 `nvboard.py` 生成绑定代码：
   ```bash
   python3 $NVBOARD_HOME/scripts/nvboard.py \
     --config npc/nvboard.config --module lab7_top \
     --verilog npc/vsrc/lab7_fsm_ps2.v
   ```
3. **C++ 仿真主程序**：在 Verilator 仿真入口中调用 `nvboard_bind_all_pins(&dut); nvboard_init();`，在时钟循环中交替调用 `nvboard_update()` 与 DUT 的 `eval()`，即可在 GUI 中操作开关/查看数码管。绑定文件由 NVBoard 自动生成。

## NVBoard 示例配置（npc/nvboard.config）

```text
clock  clk             # 仿真时钟，由 NVBoard 驱动
switch rst_n           # 复位开关
switch w               # 状态机输入 w
ps2     ps2_clk ps2_data  # PS/2 接口双线
led     fsm_out
led[3:0] fsm_state
led[7:0] scan_code
led[7:0] ascii_code
led[15:0] key_count
led     released
```

根据自己的 NVBoard 皮肤，可将 `led` 替换为数码管/矩阵 LED。生成绑定后即可在 GUI 中：
- 切换 `w` 或复位观察 FSM 走向；
- 插入 PS/2 键盘后查看当前扫描码、ASCII 码和累积按键计数；
- 释放按键时，`released` 灯亮起且低位显示清零，对应验收要求中的“松开全灭”。

## 代码位置
- 顶层与子模块实现：`npc/vsrc/lab7_fsm_ps2.v`
- NVBoard 绑定示例：`npc/nvboard.config`

将以上文件加入工程并按 NVBoard 指南生成仿真脚手架，即可完成实验七的核心逻辑与图形化调试环境接入。
