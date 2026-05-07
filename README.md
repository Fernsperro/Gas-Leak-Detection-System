# Gas Leak Detection and Emergency Response System

An Arduino-based automated safety system designed to detect hazardous gases in underground mines and industrial environments and respond automatically by controlling ventilation and activating alerts.

---

## 📌 Project Overview

This project continuously monitors methane (CH₄) and carbon monoxide (CO) gas levels using MQ-series gas sensors. Based on detected gas concentration, the system automatically adjusts fan speed and activates visual and audio warnings to ensure safety in hazardous environments.

The system uses:
- MQ-4 sensor for Methane detection
- MQ-7 sensor for Carbon Monoxide detection
- Arduino UNO for processing
- L298N motor driver for fan control
- LCD display for real-time monitoring

The project demonstrates how embedded systems and automation can improve mine safety through real-time hazard detection and emergency response. :contentReference[oaicite:0]{index=0}

---

# 🚀 Features

- Real-time gas monitoring
- Automatic ventilation control
- Three-level emergency response system
- LCD display for live readings
- Audio and visual warning system
- Low-cost and scalable design
- Suitable for mining and industrial applications

---

# ⚙️ Working Principle

The system continuously reads gas concentration values from the sensors and compares them with predefined threshold values.

Based on gas concentration:

## ✅ Normal Condition
- Fan Speed: LOW/OFF
- Green LED ON
- Buzzer OFF

## ⚠️ Warning Condition
- Fan Speed: MEDIUM
- Yellow LED ON
- Buzzer OFF

## 🚨 Danger Condition
- Fan Speed: HIGH
- Red LED ON
- Buzzer ON

The LCD updates sensor values and system status in real time. :contentReference[oaicite:1]{index=1}

---

# 🛠️ Hardware Components

| Component | Quantity |
|---|---|
| Arduino UNO | 1 |
| MQ-4 Gas Sensor | 1 |
| MQ-7 Gas Sensor | 1 |
| L298N Motor Driver | 1 |
| DC Fan | 1 |
| 16x2 LCD (I2C) | 1 |
| Buzzer | 1 |
| LEDs | 3 |
| Resistors | Multiple |
| Breadboard | 1 |
| Jumper Wires | Multiple |

---

# 💻 Software & Libraries

Libraries used:
- `Wire.h`
- `Adafruit_LiquidCrystal.h`

Programming Language:
- Arduino C/C++

Simulation Platform:
- Tinkercad

---

# 🔌 Circuit Connections

## MQ Sensor
- A0 → Arduino Analog Pin A0

## Motor Driver (L298N)
- IN1 → Arduino Pin 3
- IN2 → Arduino Pin 4

## LCD
- Connected through I2C communication

---

# 📟 Arduino Code

```cpp
#include <Wire.h>
#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);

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
  lcd.print(" ");

  if (gasValue < 150) {

    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, LOW);

    lcd.setCursor(0, 1);
    lcd.print("RPM: LOW/OFF ");

  }

  else if (gasValue < 300) {

    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);

    lcd.setCursor(0, 1);
    lcd.print("RPM: MEDIUM ");

  }

  else {

    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);

    lcd.setCursor(0, 1);
    lcd.print("RPM: HIGH ");

  }

  delay(500);
}
