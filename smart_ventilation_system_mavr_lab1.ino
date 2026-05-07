#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0); // for 0x20

int gasSensor = A0;
int motorPin1 = 3;
int motorPin2 = 4;

int gasValue = 0;

void setup() {
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);

  Serial.begin(9600);

  lcd.begin(16, 2);
  lcd.setBacklight(1);

  lcd.setCursor(0, 0);
  lcd.print("Gas Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {
  gasValue = analogRead(gasSensor);
  Serial.println(gasValue);

  lcd.setCursor(0, 0);
  lcd.print("Gas:");
  lcd.print(gasValue);
  lcd.print("   ");

  if (gasValue < 150) {
    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, LOW);
    lcd.setCursor(0, 1);
    lcd.print("RPM: LOW/OFF   ");
  }
  else if (gasValue < 300) {
    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);
    lcd.setCursor(0, 1);
    lcd.print("RPM: MEDIUM    ");
  }
  else {
    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);
    lcd.setCursor(0, 1);
    lcd.print("RPM: HIGH      ");
  }

  delay(500);
}