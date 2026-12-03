#include <LiquidCrystal.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
// Датчиктер
const int TEMP_PIN = A0;
const int LIGHT_PIN = A1;
const int PIR_PIN = 6;
// Орындаушы құрылғылар
const int LED_PIN = 7;
const int PIEZO_PIN = 8;
// Шекті мәндер
const int DARK_LIMIT = 500;
const float TEMP_LIMIT = 30.0;
// Жүйе айнымалылары
float temperature = 0.0;
int lightValue = 0;
bool motionDetected = false;
bool lightOn = false;
bool alarmOn = false;
// Температураны оқу
float readTemperature() {
int sensorValue = analogRead(TEMP_PIN);
float voltage = sensorValue * 5.0 / 1023.0;
return (voltage - 0.5) * 100.0;
}
// Жарық деңгейін оқу
int readLightLevel() {
return analogRead(LIGHT_PIN);
}
// Қозғалысты анықтау
bool checkMotion() {
return digitalRead(PIR_PIN) == HIGH;
}
// Автоматты жарықтандыру
void controlLighting() {
bool isDark = lightValue < DARK_LIMIT;
lightOn = isDark && motionDetected;
digitalWrite(LED_PIN, lightOn ? HIGH : LOW);
}
// Температуралық ескерту
void controlAlarm() {
alarmOn = temperature > TEMP_LIMIT;
if (alarmOn) {
tone(PIEZO_PIN, 1000);
} else {
noTone(PIEZO_PIN);
}
}
// LCD дисплейін жаңарту
void updateDisplay() {
lcd.setCursor(0, 0);
lcd.print("Temp:");
lcd.print(temperature, 1);
lcd.print(" C ");
lcd.setCursor(0, 1);
if (alarmOn) {
lcd.print("TEMP WARNING ");
} else if (lightOn) {
lcd.print("LIGHT ON ");
} else {
lcd.print("SYSTEM NORMAL ");
}
}
// Диагностикалық ақпарат
void printDiagnostics() {
Serial.print("Temp: ");
Serial.print(temperature);
Serial.print(" | Light: ");
Serial.print(lightValue);
Serial.print(" | Motion: ");
Serial.print(motionDetected);
Serial.print(" | LED: ");
Serial.print(lightOn);
Serial.print(" | Alarm: ");
Serial.println(alarmOn);
}
void setup() {
pinMode(PIR_PIN, INPUT);
pinMode(LED_PIN, OUTPUT);
pinMode(PIEZO_PIN, OUTPUT);
lcd.begin(16, 2);
Serial.begin(9600);
digitalWrite(LED_PIN, LOW);
noTone(PIEZO_PIN);
}
void loop() {
// 1. Мәліметтерді жинау
temperature = readTemperature();
lightValue = readLightLevel();
motionDetected = checkMotion();
// 2. Басқару
controlLighting();
controlAlarm();
// 3. Ақпаратты көрсету
updateDisplay();
printDiagnostics();
delay(300);
}
