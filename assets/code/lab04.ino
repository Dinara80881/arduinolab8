// №4 зертханалық жұмыс: PWM арқылы LED жарықтығын реттеу
// Сұлба: D9 (~PWM) -> 220 Ом -> LED анод (+), LED катод (-) -> GND

const int LED_PIN = 9;
const int levels[] = {0, 64, 128, 192, 255};

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  for (int i = 0; i < 5; i++) {
    analogWrite(LED_PIN, levels[i]);
    delay(1000);
  }
}
