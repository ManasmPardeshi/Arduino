const int leds[] = {PB0, PB7, PB14};

unsigned long previousMillis = 0;
const long blinkInterval = 500;

int currentLed = 0;

void setup() {
  for (int i = 0; i < 3; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
}

void loop() {
  if (millis() - previousMillis >= blinkInterval) {
    previousMillis = millis();

    for (int i = 0; i < 3; i++) {
      digitalWrite(leds[i], LOW);
    }

    digitalWrite(leds[currentLed], HIGH);

    currentLed = (currentLed + 1) % 3;
  }
}