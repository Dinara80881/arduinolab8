#include <LiquidCrystal.h>
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
const int TEMP_PIN = A0;
const int PIEZO_PIN = 8;
void setup() {
lcd.begin(16, 2);
pinMode(PIEZO_PIN, OUTPUT);
}
void loop() {
int sensorValue = analogRead(TEMP_PIN);
float voltage = sensorValue * 5.0 / 1023.0;
float temperature = (voltage - 0.5) * 100.0;
lcd.setCursor(0, 0);
lcd.print("Temp: ");
lcd.print(temperature, 1);
lcd.print(" C ");
lcd.setCursor(0, 1);
if (temperature < 20.0) {
lcd.print("Status: COLD ");
}
else if (temperature <= 30.0) {
lcd.print("Status: NORMAL ");
}
else {
lcd.print("Status: HOT ");
}
if (temperature > 35.0) {
tone(PIEZO_PIN, 1000);
} else {
noTone(PIEZO_PIN);
}
delay(500);
}
