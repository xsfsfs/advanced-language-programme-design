const int LED_PIN = 2;

const long UNIT_MS = 200;
const long DOT_MS = 1 * UNIT_MS;
const long DASH_MS = 3 * UNIT_MS;
const long SYMBOL_GAP_MS = 1 * UNIT_MS;
const long LETTER_GAP_MS = 3 * UNIT_MS;
const long MESSAGE_GAP_MS = 7 * UNIT_MS;

const long PATTERN[] = {
  DOT_MS, -SYMBOL_GAP_MS,
  DOT_MS, -SYMBOL_GAP_MS,
  DOT_MS, -LETTER_GAP_MS,
  DASH_MS, -SYMBOL_GAP_MS,
  DASH_MS, -SYMBOL_GAP_MS,
  DASH_MS, -LETTER_GAP_MS,
  DOT_MS, -SYMBOL_GAP_MS,
  DOT_MS, -SYMBOL_GAP_MS,
  DOT_MS, -MESSAGE_GAP_MS
};

const int PATTERN_LENGTH = sizeof(PATTERN) / sizeof(PATTERN[0]);

int patternIndex = 0;
unsigned long previousMillis = 0;

void applyPatternStep() {
  bool ledOn = PATTERN[patternIndex] > 0;
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

  if (ledOn) {
    Serial.println(PATTERN[patternIndex] == DASH_MS ? "DASH" : "DOT");
  } else {
    Serial.println("GAP");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("ex03: SOS playback started");
  previousMillis = millis();
  applyPatternStep();
}

void loop() {
  unsigned long currentMillis = millis();
  unsigned long duration = (unsigned long)abs(PATTERN[patternIndex]);

  if (currentMillis - previousMillis >= duration) {
    previousMillis = currentMillis;
    patternIndex = (patternIndex + 1) % PATTERN_LENGTH;
    applyPatternStep();
  }
}
