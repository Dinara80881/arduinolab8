#include <LiquidCrystal.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
const int TEMP_PIN = A0;
const int LIGHT_PIN = A1;
const int PIR_PIN = 6;
const int LED_PIN = 7;
const int PIEZO_PIN = 8;
const int DARK_LIMIT = 500;
const float TEMP_LIMIT = 30.0;
void setup() {
lcd.begin(16, 2);
pinMode(PIR_PIN, INPUT);
pinMode(LED_PIN, OUTPUT);
pinMode(PIEZO_PIN, OUTPUT);
Serial.begin(9600);
}
void loop() {
// 1. Датчиктерден мәлімет алу
int tempValue = analogRead(TEMP_PIN);
int lightValue = analogRead(LIGHT_PIN);
bool motionDetected = digitalRead(PIR_PIN) == HIGH;
// 2. Температураны есептеу
float voltage = tempValue * 5.0 / 1023.0;
float temperature = (voltage - 0.5) * 100.0;
// 3. Жарық деңгейін анықтау
bool isDark = lightValue < DARK_LIMIT;
// 4. Автоматты жарықтандыру
bool lightOn = isDark && motionDetected;
digitalWrite(LED_PIN, lightOn ? HIGH : LOW);
// 5. Температуралық ескерту
bool highTemperature = temperature > TEMP_LIMIT;
if (highTemperature) {
tone(PIEZO_PIN, 1000);
} else {
noTone(PIEZO_PIN);
}
// 6. LCD дисплейіне ақпарат шығару
lcd.setCursor(0, 0);
lcd.print("Temp:");
lcd.print(temperature, 1);
lcd.print(" C ");
lcd.setCursor(0, 1);
if (highTemperature) {
lcd.print("TEMP WARNING ");
} else if (lightOn) {
lcd.print("LIGHT ON ");
} else {
lcd.print("ROOM NORMAL ");
}
// 7. Serial Monitor
Serial.print("Temp: ");
Serial.print(temperature);
Serial.print(" | Light: ");
Serial.print(lightValue);
Serial.print(" | Motion: ");
Serial.print(motionDetected);
Serial.print(" | LED: ");
Serial.println(lightOn);
delay(300);
}
