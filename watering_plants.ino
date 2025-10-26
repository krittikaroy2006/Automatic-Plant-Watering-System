#include <LedControl.h>  // Library for controlling LED matrix

// Pins for LED matrix (DIN, CLK, CS)
LedControl lc = LedControl(12, 11, 10, 1);

#define SOIL_PIN A0
#define RELAY_PIN 7

int soilValue = 0;
int threshold = 500; // Adjust based on your sensor calibration

void setup() {
  Serial.begin(9600);

  // Initialize relay
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // Initialize LED matrix
  lc.shutdown(0, false);  // Turn on display
  lc.setIntensity(0, 8);  // Brightness (0–15)
  lc.clearDisplay(0);     // Clear display

  Serial.println("Automatic Plant Watering System Started");
}

void loop() {
  soilValue = analogRead(SOIL_PIN);
  Serial.print("Soil Moisture Value: ");
  Serial.println(soilValue);

  if (soilValue > threshold) {
    // Soil is dry
    digitalWrite(RELAY_PIN, HIGH);
    showText("DRY");
    Serial.println("Soil is DRY → Watering ON");
  } else {
    // Soil is wet
    digitalWrite(RELAY_PIN, LOW);
    showText("WET");
    Serial.println("Soil is WET → Watering OFF");
  }

  delay(2000);
}

void showText(String text) {
  lc.clearDisplay(0);

  if (text == "DRY") {
    // Display “D”
    lc.setRow(0, 0, B01111110);
    lc.setRow(0, 1, B01000010);
    lc.setRow(0, 2, B01000010);
    lc.setRow(0, 3, B01000010);
    lc.setRow(0, 4, B01111110);
  } else if (text == "WET") {
    // Display “W”
    lc.setRow(0, 0, B01000010);
    lc.setRow(0, 1, B01010010);
    lc.setRow(0, 2, B01010110);
    lc.setRow(0, 3, B01010110);
    lc.setRow(0, 4, B01000010);
  }
}
