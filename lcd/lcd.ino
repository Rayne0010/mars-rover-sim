/*
  Mars Rover Simulator - LCD Arduino
  TEJ3M Project

  Displays soil moisture readings on a 16x2 LCD.
  Runs on a separate Arduino to offload pins from the main board.
  Shows a custom danger character when moisture drops below 25%.
*/

#include <LiquidCrystal.h>

LiquidCrystal lcd(11, 12, 2, 3, 4, 5);

int potPin1 = A0;
int pot1;

// Custom danger/warning character
byte customChar[8] = {
  0b00000,
  0b00100,
  0b00100,
  0b01010,
  0b01010,
  0b11111,
  0b11011,
  0b11111
};

void setup() {
  lcd.begin(16, 2);
  lcd.createChar(0, customChar);
  lcd.setCursor(0, 0);
  lcd.print("Moisture: ...");

  pinMode(potPin1, INPUT);
  Serial.begin(9600);
}

void loop() {
  pot1 = analogRead(potPin1);
  simulateSoilMoisture(pot1);
  delay(200);  // Limit refresh rate to reduce flicker
}

void simulateSoilMoisture(int potValue) {
  int moisture = map(potValue, 0, 1023, 0, 100);
  Serial.print("Soil Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(moisture);
  lcd.print("% ");

  // Show danger icon if moisture is critically low
  if (moisture < 25) {
    lcd.write((byte)0);
  } else {
    lcd.print(" ");
  }
}
