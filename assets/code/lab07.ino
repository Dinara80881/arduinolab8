// №7 зертханалық жұмыс: батырма арқылы дыбыстық және жарықтық дабыл
// Button D2 -> GND (INPUT_PULLUP)
// Piezo (+) D8, Piezo (-) GND
// D9 -> 220 ohm -> LED (+), LED (-) -> GND
const int BUTTON_PIN = 2;
const int PIEZO_PIN = 8;
const int LED_PIN = 9;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(PIEZO_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;

  if (pressed) {
    digitalWrite(LED_PIN, HIGH);
    tone(PIEZO_PIN, 1000);
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(PIEZO_PIN);
  }

  Serial.println(pressed ? "PRESSED: ALARM ON" : "RELEASED: ALARM OFF");
  delay(30);
}
