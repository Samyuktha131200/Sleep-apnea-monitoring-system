#include <Wire.h>
#define MAX30100_ADDR   0x57
#define REG_MODE        0x06
#define REG_SPO2        0x07
#define REG_LED         0x09
#define REG_FIFO_DATA   0x05
#define MPU6050_ADDR    0x68
#define REG_PWR_MGMT    0x6B
#define REG_ACCEL_X     0x3B
const int SOUND_PIN = A0;
const int BUZZER_PIN = 8;
void writeReg(uint8_t addr, uint8_t reg, uint8_t val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}
uint8_t readReg(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(addr, (uint8_t)1);
  return Wire.read();
}
void initMAX30100() {
  writeReg(MAX30100_ADDR, REG_MODE, 0x03);
  writeReg(MAX30100_ADDR, REG_SPO2, 0x27);
  writeReg(MAX30100_ADDR, REG_LED,  0x24);
}
uint16_t readIR() {
  Wire.beginTransmission(MAX30100_ADDR);
  Wire.write(REG_FIFO_DATA);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MAX30100_ADDR, (uint8_t)4);
  uint16_t ir  = ((uint16_t)Wire.read() << 8) | Wire.read();
  uint16_t red = ((uint16_t)Wire.read() << 8) | Wire.read();
  return ir;
}
void initMPU6050() {
  writeReg(MPU6050_ADDR, REG_PWR_MGMT, 0x00);
}
float readMovement() {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(REG_ACCEL_X);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)6);
  int16_t ax = ((int16_t)Wire.read() << 8) | Wire.read();
  int16_t ay = ((int16_t)Wire.read() << 8) | Wire.read();
  int16_t az = ((int16_t)Wire.read() << 8) | Wire.read();
  return sqrt((float)ax*ax + (float)ay*ay + (float)az*az) / 16384.0;
}
void setup() {
  Serial.begin(9600);
  delay(3000);
  Wire.begin();
  pinMode(BUZZER_PIN, OUTPUT);
  initMAX30100();
  Serial.println("MAX30100 ready!");
  initMPU6050();
  Serial.println("MPU6050 ready!");
  Serial.println("Sleep Monitor Started!");
}
void loop() {
  uint16_t ir = readIR();
  bool validReading = ir > 5000;
  bool lowOxygen = validReading && ir < 20000;
  float movement = readMovement();
  int soundLevel = analogRead(SOUND_PIN);
  Serial.print("IR: ");          Serial.print(ir);
  Serial.print(" | Movement: "); Serial.print(movement, 2);
  Serial.print(" | Sound: ");    Serial.println(soundLevel);
  bool apneaAlert = false;
  if (lowOxygen) {
    Serial.println("WARNING: Low IR - possible apnea!");
    apneaAlert = true;
  }
  if (soundLevel > 600) {
    Serial.println("Snoring detected!");
    apneaAlert = true;
  }
  if (movement < 0.05 && lowOxygen) {
    Serial.println("ALERT: No movement + low IR - wake up!");
    apneaAlert = true;
  }
  if (apneaAlert) {
    tone(BUZZER_PIN, 1000, 500);
    delay(600);
    noTone(BUZZER_PIN);
  }
  delay(100);
}
