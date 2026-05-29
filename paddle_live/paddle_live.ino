#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

float offX, offY, offZ;

void setup() {
  Serial.begin(500000);
  Wire.begin(21, 22);
  Wire.setClock(400000);

  if (!mpu.begin(0x68)) {
    Serial.println("MPU6050 not found");
    while (1) delay(10);
  }

  mpu.setGyroRange(MPU6050_RANGE_2000_DEG);
  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
  // Widest bandwidth — preserve the sharp ball-impact transient (was 44 Hz, which flattened soft hits)
  mpu.setFilterBandwidth(MPU6050_BAND_260_HZ);
  delay(100);

  // Bias calibration — hold paddle still
  Serial.println("CALIBRATING");
  double sx = 0, sy = 0, sz = 0;
  for (int i = 0; i < 500; i++) {
    sensors_event_t accel, gyro, temp;
    mpu.getEvent(&accel, &gyro, &temp);
    sx += gyro.gyro.x;
    sy += gyro.gyro.y;
    sz += gyro.gyro.z;
    delay(2);
  }
  offX = sx / 500.0;
  offY = sy / 500.0;
  offZ = sz / 500.0;

  Serial.println("READY");
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  // Convert rad/s → dps to match browser expectation
  float gx = (gyro.gyro.x - offX) * 57.2958f;
  float gy = (gyro.gyro.y - offY) * 57.2958f;
  float gz = (gyro.gyro.z - offZ) * 57.2958f;

  Serial.print(millis());                          Serial.print(',');
  Serial.print(gx, 4);                            Serial.print(',');
  Serial.print(gy, 4);                            Serial.print(',');
  Serial.print(gz, 4);                            Serial.print(',');
  Serial.print(accel.acceleration.x, 4);          Serial.print(',');
  Serial.print(accel.acceleration.y, 4);          Serial.print(',');
  Serial.println(accel.acceleration.z, 4);

  // No delay — sample as fast as I2C + serial allow (~400-500 Hz) to catch the impact peak
}
