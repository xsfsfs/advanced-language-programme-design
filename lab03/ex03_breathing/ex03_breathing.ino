const int LED_PIN = 2;
const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;
const int MAX_DUTY = 255;
const int STEP_DELAY_MS = 10;

void setup() {
  Serial.begin(115200);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RESOLUTION);
}

void loop() {
  for (int dutyCycle = 0; dutyCycle <= MAX_DUTY; dutyCycle++) {
    ledcWrite(LED_PIN, dutyCycle);
    delay(STEP_DELAY_MS);
  }

  for (int dutyCycle = MAX_DUTY; dutyCycle >= 0; dutyCycle--) {
    ledcWrite(LED_PIN, dutyCycle);
    delay(STEP_DELAY_MS);
  }

  Serial.println("Breathing cycle completed");
}
