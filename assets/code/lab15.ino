const int LDR_PIN = A0;
const int LED_PIN = 8;
const int DARK_LIMIT = 500;
void setup() {
pinMode(LED_PIN, OUTPUT);
Serial.begin(9600);
}
void loop() {
int lightValue = analogRead(LDR_PIN);
bool isDark = lightValue < DARK_LIMIT;
if (isDark) {
digitalWrite(LED_PIN, HIGH);
Serial.println("Dark: Light ON");
} else {
digitalWrite(LED_PIN, LOW);
Serial.println("Bright: Light OFF");
}
Serial.print("LDR: ");
Serial.println(lightValue);
delay(200);
}
