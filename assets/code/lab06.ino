// №6 зертханалық жұмыс: TMP36 температура датчигі және LED ескерту
// TMP36: +Vs -> 5V, Vout -> A0, GND -> GND
// LED: D8 -> 220 Ом -> анод (+), катод (-) -> GND

const int TEMP_PIN = A0;
const int LED_PIN = 8;
const float TEMP_LIMIT = 30.0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(TEMP_PIN);
  float voltage = raw * 5.0 / 1023.0;
  float tempC = (voltage - 0.5) * 100.0;

  if (tempC > TEMP_LIMIT) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  Serial.print("Temp: ");
  Serial.print(tempC, 1);
  Serial.println(" C");

  delay(500);
}
