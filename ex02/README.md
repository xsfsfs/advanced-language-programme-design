# ex02: 1Hz LED blink with millis()

Goal: use Arduino `millis()` to blink an LED at a stable 1Hz rate without using `delay()`.

`millis()` returns the number of milliseconds since the Arduino board started running the current program. The return type is `unsigned long`, and the value rolls over after about 50 days. For stable timing, compare elapsed time with subtraction:

```cpp
if (currentMillis - previousMillis >= interval) {
  previousMillis = currentMillis;
}
```

This pattern keeps working correctly across rollover.

Reference: <https://docs.arduino.cc/language-reference/en/functions/time/millis/>

## Run

1. Open `ex02_blink1hz/ex02_blink1hz.ino` in Arduino IDE.
2. Select the ESP32 board and port.
3. Upload the sketch.
4. Open Serial Monitor at 115200 baud. The LED should toggle every 500 ms, producing one full on/off cycle per second.
