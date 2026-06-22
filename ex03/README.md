# ex03: SOS LED message with millis()

Goal: use Arduino `millis()` to play an SOS LED message without using `delay()`.

SOS timing:

- S: three short flashes.
- O: three long flashes.
- S: three short flashes.
- After each SOS message, the LED stays off for a longer pause before the sequence repeats.

The sketch uses a small timing table. Positive durations mean LED on; negative durations mean LED off. The loop compares elapsed time with `millis()` and advances one step at a time.

## Results

- Photo: [results/sos_result.jpg](results/sos_result.jpg)
- Video: [results/sos_result.mp4](results/sos_result.mp4)
