// №5 зертханалық жұмыс: LDR арқылы автоматты жарықтандыру
// Электрлік сұлба: 5V -> LDR -> A0 -> 10 кОм -> GND
// LED: D8 -> 220 Ом -> LED (+); LED (-) -> GND

const int LDR_PIN = A0;
const int LED_PIN = 8;
const int DARK_LIMIT = 500;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int lightValue = analogRead(LDR_PIN);

  if (lightValue < DARK_LIMIT) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  Serial.println(lightValue);
  delay(200);
}
