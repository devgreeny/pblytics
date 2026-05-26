#include <Wire.h>

#define GYRO_ADDR   0x6B
#define REG_CTRL1   0x20
#define REG_OUT_X_L 0x28

// 245 dps full-scale range → 8.75 mdps/LSB
#define SCALE 0.00875f

float offsetX, offsetY, offsetZ;

void writeReg(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(GYRO_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

void readRaw(int16_t &x, int16_t &y, int16_t &z) {
  Wire.beginTransmission(GYRO_ADDR);
  Wire.write(REG_OUT_X_L | 0x80); // MSB = auto-increment burst
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)GYRO_ADDR, (uint8_t)6);
  uint8_t buf[6];
  for (int i = 0; i < 6; i++) buf[i] = Wire.read();
  x = (int16_t)(buf[1] << 8 | buf[0]);
  y = (int16_t)(buf[3] << 8 | buf[2]);
  z = (int16_t)(buf[5] << 8 | buf[4]);
}

void calibrate() {
  Serial.println("# Calibrating — keep paddle flat for 3 seconds...");
  long sx = 0, sy = 0, sz = 0;
  const int N = 500;
  for (int i = 0; i < N; i++) {
    int16_t x, y, z;
    readRaw(x, y, z);
    sx += x; sy += y; sz += z;
    delay(6); // 500 samples × 6ms ≈ 3s
  }
  offsetX = (float)sx / N;
  offsetY = (float)sy / N;
  offsetZ = (float)sz / N;
  Serial.println("# Calibration done. Send 'r' to record, 's' to stop.");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22); // SDA=GPIO21, SCL=GPIO22
  Wire.setClock(400000);

  // 0xCF = 800Hz ODR, normal mode, all axes enabled
  writeReg(REG_CTRL1, 0xCF);
  delay(100);

  calibrate();
}

bool recording = false;
unsigned long startTime = 0;

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == 'r' && !recording) {
      Serial.println("DATA_START");
      startTime = millis();
      recording = true;
    } else if (c == 's' && recording) {
      recording = false;
      Serial.println("DATA_END");
    }
  }

  if (recording) {
    int16_t rx, ry, rz;
    readRaw(rx, ry, rz);
    float gx = (rx - offsetX) * SCALE;
    float gy = (ry - offsetY) * SCALE;
    float gz = (rz - offsetZ) * SCALE;
    Serial.print(millis() - startTime);
    Serial.print(',');
    Serial.print(gx, 4);
    Serial.print(',');
    Serial.print(gy, 4);
    Serial.print(',');
    Serial.println(gz, 4);
    delay(10); // ~100 Hz
  }
}
