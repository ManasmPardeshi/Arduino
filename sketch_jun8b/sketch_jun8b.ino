const int btnPin = PC13;
const int ledPin = PB0;

int buttonState;
int lastButtonReading = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

int mode = 0; // 0=OFF, 1=ON, 2=BLINK

unsigned long previousMillis = 0;
const long blinkInterval = 500;
bool ledState = LOW;

void setup() {
  pinMode(btnPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int reading = digitalRead(btnPin);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {

    if (reading != buttonState) {
      buttonState = reading;

      // USER button pressed
      if (buttonState == LOW) {
        mode++;
        if (mode > 2) mode = 0;
      }
    }
  }

  lastButtonReading = reading;

  // LED behavior based on mode
  switch (mode) {

    case 0: // OFF
      digitalWrite(ledPin, LOW);
      break;

    case 1: // ON
      digitalWrite(ledPin, HIGH);
      break;

    case 2: // BLINK
      if (millis() - previousMillis >= blinkInterval) {
        previousMillis = millis();
        ledState = !ledState;
        digitalWrite(ledPin, ledState);
      }
      break;
  }
}
