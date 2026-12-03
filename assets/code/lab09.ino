#include <Servo.h>

// №9 зертханалық жұмыс: HC-SR04 арқылы автоматты шлагбаум
Servo barrier;

const int TRIG_PIN = 10;
const int ECHO_PIN = 11;
const int SERVO_PIN = 9;
const float LIMIT_CM = 20.0;

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  barrier.attach(SERVO_PIN);
  barrier.write(0);               // Бастапқы күй: жабық
  Serial.begin(9600);
}

void loop() {
  // Ультрадыбыстық импульс жіберу
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Echo сигналының ұзақтығы (30 мс таймаут)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    barrier.write(0);           // Жаңғырық жоқ: қауіпсіз жабық күй
    Serial.println("No echo | Gate CLOSED");
    delay(250);
    return;
  }

  float distanceCm = duration * 0.0343 / 2.0;
  Serial.print("Distance: ");
  Serial.print(distanceCm, 1);
  Serial.print(" cm | ");

  if (distanceCm < LIMIT_CM) {
    barrier.write(90);          // 20 см-ден жақын: ашық
    Serial.println("Gate OPEN");
  } else {
    barrier.write(0);           // 20 см немесе одан алыс: жабық
    Serial.println("Gate CLOSED");
  }
  delay(250);
}
