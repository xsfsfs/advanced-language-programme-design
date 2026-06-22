const int LED_PIN = 2;

const int DOT_MS = 200;
const int DASH_MS = 600;
const int SYMBOL_GAP_MS = 200;
const int LETTER_GAP_MS = 600;
const int MESSAGE_GAP_MS = 2000;

void flashLed(int onTimeMs) {
  digitalWrite(LED_PIN, HIGH);
  delay(onTimeMs);
  digitalWrite(LED_PIN, LOW);
  delay(SYMBOL_GAP_MS);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    flashLed(DOT_MS);
  }
  delay(LETTER_GAP_MS);

  for (int i = 0; i < 3; i++) {
    flashLed(DASH_MS);
  }
  delay(LETTER_GAP_MS);

  for (int i = 0; i < 3; i++) {
    flashLed(DOT_MS);
  }
  delay(MESSAGE_GAP_MS);
}
