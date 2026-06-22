const int LED_PIN = 2;
const unsigned long HALF_PERIOD_MS = 500;

bool ledState = LOW;
unsigned long previousMillis = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, ledState);
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= HALF_PERIOD_MS) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}
