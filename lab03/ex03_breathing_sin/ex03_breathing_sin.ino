#include <math.h>

const int LED_PIN = 2;
const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;
const int MAX_DUTY = 255;
const int STEPS = 120;
const int STEP_DELAY_MS = 20;

void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);
}

void loop() {
  for (int step = 0; step < STEPS; step++) {
    float angle = (2.0 * PI * step) / STEPS;
    int dutyCycle = (int)((1.0 - cos(angle)) * 0.5 * MAX_DUTY);
    ledcWrite(LED_PIN, dutyCycle);
    delay(STEP_DELAY_MS);
  }

  Serial.println("Sine breathing cycle completed");
}
