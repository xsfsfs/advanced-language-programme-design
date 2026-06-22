# ex02: 1Hz LED blink with millis()

Goal: use Arduino `millis()` to blink an LED at a stable 1Hz rate without using `delay()`.

`millis()` returns the number of milliseconds since the Arduino board started running the current program. The return type is `unsigned long`, and the value rolls over after about 50 days. For stable timing, compare elapsed time with subtraction:

```cpp
if (currentMillis - previousMillis >= interval) {
  previousMillis = currentMillis;
}
```

This pattern keeps working correctly across rollover.
