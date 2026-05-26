// I2C scanner — finds what device address the gyro responds on.
// Open Serial Monitor at 115200 baud after flashing.

#include <Wire.h>

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);

  Wire.begin(21, 22); // SDA=21, SCL=22 (ESP32 defaults)
  Serial.println("\nI2C scanner starting...");
}

void loop() {
  byte count = 0;

  Serial.println("Scanning...");
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("Device found at 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      count++;
    }
  }

  if (count == 0)
    Serial.println("No devices found. Check wiring.");
  else
    Serial.println("Done.\n");

  delay(3000);
}
