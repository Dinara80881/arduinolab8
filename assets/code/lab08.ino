// №8 зертханалық жұмыс. HC-SR04: қашықтық және кедергі дабылы
// HC-SR04: VCC=5V, GND=GND, TRIG=D10, ECHO=D11
// LED: D8 -> 220 Ом -> LED(+) ; LED(-) -> GND
// Piezo: D9 -> (+), GND -> (-)
const int TRIG_PIN = 10;
const int ECHO_PIN = 11;
const int LED_PIN = 8;
const int PIEZO_PIN = 9;
const float LIMIT_CM = 20.0;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PIEZO_PIN, OUTPUT);
  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(9600);
}

void loop() {
  // 10 мкс импульс арқылы өлшеуді бастау
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Жаңғырық ұзақтығын өлшеу; 30 мс кейін күту тоқтайды
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  // Жаңғырық қабылданбаса, жалған дабыл бермеу
  if (duration == 0) {
    digitalWrite(LED_PIN, LOW);
    noTone(PIEZO_PIN);
    Serial.println("Echo not detected");
    delay(250);
    return;
  }

  float distanceCm = duration * 0.0343 / 2.0;
  Serial.print("Distance: ");
  Serial.print(distanceCm, 1);
  Serial.println(" cm");

  if (distanceCm < LIMIT_CM) {
    digitalWrite(LED_PIN, HIGH);
    tone(PIEZO_PIN, 1000);
  } else {
    digitalWrite(LED_PIN, LOW);
    noTone(PIEZO_PIN);
  }

  delay(250);
}
