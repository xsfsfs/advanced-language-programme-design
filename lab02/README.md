# lab02: Arduino LED basics

本实验包含两个 Arduino 示例：

- `ex02_led_blink`: 使用 `delay()` 控制 LED 亮灭，并通过串口输出状态。
- `ex02_led_sos`: 使用 `delay()` 播放 SOS 闪烁序列。

默认使用 ESP32 常见板载 LED 引脚 GPIO2。如使用外接 LED，请将 `LED_PIN` 改为实际接线引脚。
