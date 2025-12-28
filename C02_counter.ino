#include <Arduino.h>
#include "MHZ19.h"
#include <LiquidCrystal_I2C.h>

#define BAUDRATE 9600

// ===== RGB LED PINS=====
#define RED_PIN 42
#define GREEN_PIN 50
#define BLUE_PIN 46

MHZ19 myMHZ19;
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long getDataTimer = 0;

void setup() {
  // ===== SERIAL =====
  Serial.begin(9600);        // USB Monitor
  Serial1.begin(BAUDRATE);   // MH-Z19C (RX19 TX18)

  // ===== CO2 SENSOR =====
  myMHZ19.begin(Serial1);
  myMHZ19.autoCalibration(false);

  // ===== RGB LED =====
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // ===== LCD =====
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("CO2 SENSOR");
  lcd.setCursor(0, 1);
  lcd.print("Baslatiliyor");
  delay(2000);
  lcd.clear();
}

void loop() {
  if (millis() - getDataTimer >= 2000) {

    int CO2 = myMHZ19.getCO2();
    int8_t Temp = myMHZ19.getTemperature();

    // ===== SERIAL MONITOR =====
    Serial.print("CO2 (ppm): ");
    Serial.println(CO2);
    Serial.print("Temperature (C): ");
    Serial.println(Temp);

    // ===== LCD =====
    lcd.setCursor(0, 0);
    lcd.print("CO2: ");
    lcd.print(CO2);
    lcd.print(" ppm   ");

    lcd.setCursor(0, 1);
    lcd.print("Temp: ");
    lcd.print(Temp);
    lcd.print(" C     ");

  //RGB is Anode
if (CO2 < 800) {
  // Green
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, HIGH);
}
else if (CO2 >= 800 && CO2 <= 2000) { 
  // Yellow
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(BLUE_PIN, HIGH);
}
else {
  // Red
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, HIGH);
  digitalWrite(BLUE_PIN, HIGH);
}
    getDataTimer = millis();
  }
}