// №2 зертханалық жұмыс: Бағдаршамды модельдеу
// D8 → 220 Ом → қызыл LED (+)
// D9 → 220 Ом → сары LED (+)
// D10 → 220 Ом → жасыл LED (+)
// Үш LED катоды (−) → GND

const int RED_PIN = 8;
const int YELLOW_PIN = 9;
const int GREEN_PIN = 10;

void allOff() {
  digitalWrite(RED_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
}

void setup() {
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  allOff();
}

void loop() {
  allOff();
  digitalWrite(RED_PIN, HIGH);
  delay(5000);

  allOff();
  digitalWrite(YELLOW_PIN, HIGH);
  delay(2000);

  allOff();
  digitalWrite(GREEN_PIN, HIGH);
  delay(5000);
}
