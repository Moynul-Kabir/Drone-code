#include <Wire.h>

float error_x = 0, error_y = 0;
float acc_offset_x = 0, acc_offset_y = 0, acc_offset_z = 0;
unsigned long prev_time = 0;
float time_diff = 0;
float g_x = 0, g_y = 0;
float acc_x = 0, acc_y = 0, acc_z = 0;
float alpha = 0.98;
float angle_x = 0, angle_y = 0;

void calibrate_gyro() {
  float sumX = 0, sumY = 0;
  int loop = 1000;

  for (int i = 0; i < loop; i++) {
    Serial.print("calibrating");
    Wire.beginTransmission(0x68);
    Wire.write(0x43);
    Wire.endTransmission(false);
    Wire.requestFrom(0x68, 6, true);
    int16_t raw_x = Wire.read() << 8 | Wire.read();
    int16_t raw_y = Wire.read() << 8 | Wire.read();
    Wire.read(); Wire.read(); // discard Z axis

    sumX += raw_x / 32.8;
    sumY += raw_y / 32.8;
    delay(1);
  }

  error_x = sumX / loop;
  error_y = sumY / loop;
}

void calibrate_accelerometer() {
  float sumX = 0, sumY = 0, sumZ = 0;
  int loop = 3000;
  for (int i = 0; i < loop; i++) {
    

    Wire.beginTransmission(0x68);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    Wire.requestFrom(0x68, 6, true);
    int16_t raw_x = Wire.read() << 8 | Wire.read();
    int16_t raw_y = Wire.read() << 8 | Wire.read();
    int16_t raw_z = Wire.read() << 8 | Wire.read();

    sumX += raw_x / 16384.0;
    sumY += raw_y / 16384.0;
    sumZ += raw_z / 16384.0;

    delayMicroseconds(1);
  }
  acc_offset_x = sumX / loop;
  acc_offset_y = sumY / loop;
  acc_offset_z = (sumZ / loop) - 1.0;  // Subtract 1g (gravity)
}

void setup() {

  Wire.begin();
  Serial.begin(115200);
  Wire.setClock(400000);
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // calibrate_gyro();
  // calibrate_accelerometer();
  prev_time = micros();
}

void loop() {
  unsigned long current_time = micros();
  time_diff = (current_time - prev_time) / 1000000.0;
  prev_time = current_time;

  // Gyro Read
  Wire.beginTransmission(0x68);
  Wire.write(0x43);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6, true);
  int16_t gyro_raw_x = Wire.read() << 8 | Wire.read();
  int16_t gyro_raw_y = Wire.read() << 8 | Wire.read();
  Wire.read(); Wire.read(); // skip Z

  g_x = (gyro_raw_x / 32.8) - error_x;
  g_y = (gyro_raw_y / 32.8) - error_y;

  // Accelerometer Read
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 6, true);
  int16_t acc_raw_x = Wire.read() << 8 | Wire.read();
  int16_t acc_raw_y = Wire.read() << 8 | Wire.read();
  int16_t acc_raw_z = Wire.read() << 8 | Wire.read();

  acc_x = (acc_raw_x / 16384.0) - acc_offset_x;
  acc_y = (acc_raw_y / 16384.0) - acc_offset_y;
  acc_z = (acc_raw_z / 16384.0) - acc_offset_z;

  float acc_angle_x = atan2(acc_y, acc_z) * (180 / PI);
  float acc_angle_y = atan2(-acc_x, sqrt(acc_y * acc_y + acc_z * acc_z)) * (180 / PI);

  // Complementary Filter
  angle_x = alpha * (angle_x + g_x * time_diff) + (1 - alpha) * acc_angle_x;
  angle_y = alpha * (angle_y + g_y * time_diff) + (1 - alpha) * acc_angle_y;

  if (abs(angle_x) < 0.5) angle_x = 0;
  if (abs(angle_y) < 0.5) angle_y = 0;

  Serial.print("Angle X: ");
  Serial.print(angle_x);
  Serial.print("  Angle Y: ");
  Serial.println(angle_y);
  
}
