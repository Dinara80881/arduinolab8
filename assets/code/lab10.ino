const int PIR_PIN = 2;
const int LED_PIN = 8;
const int PIEZO_PIN = 9;
void setup() {
pinMode(PIR_PIN, INPUT);
pinMode(LED_PIN, OUTPUT);
pinMode(PIEZO_PIN, OUTPUT);
Serial.begin(9600);
}
void loop() {
int motionState = digitalRead(PIR_PIN);
if (motionState == HIGH) {
digitalWrite(LED_PIN, HIGH);
tone(PIEZO_PIN, 1000);
Serial.println("ALARM: Motion detected");
} else {
digitalWrite(LED_PIN, LOW);
noTone(PIEZO_PIN);
Serial.println("System monitoring");
}
delay(200);
}
