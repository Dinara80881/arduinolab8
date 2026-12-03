const int PIR_PIN = 2;
const int RELAY_PIN = 8;
const unsigned long LIGHT_DELAY = 5000;
unsigned long lastMotionTime = 0;
bool lightActive = false;
void setup() {
pinMode(PIR_PIN, INPUT);
pinMode(RELAY_PIN, OUTPUT);
digitalWrite(RELAY_PIN, LOW);
Serial.begin(9600);
}
void loop() {
int motionState = digitalRead(PIR_PIN);
unsigned long currentTime = millis();
if (motionState == HIGH) {
lastMotionTime = currentTime;
lightActive = true;
}
if (lightActive &&
currentTime - lastMotionTime >= LIGHT_DELAY) {
lightActive = false;
}
if (lightActive) {
digitalWrite(RELAY_PIN, HIGH);
} else {
digitalWrite(RELAY_PIN, LOW);
}
Serial.print("Motion: ");
Serial.print(motionState);
Serial.print(" | Light: ");
Serial.println(lightActive ? "ON" : "OFF");
delay(100);
}
