// Skyline flight controller - first version
// MCU: STM32F722RET6 (Arduino framework / STM32duino)
// What it does: checks the IMU and barometer respond, reads battery
// voltage, listens to the receiver, and holds all 4 motors OFF.
// Flight control (PID) comes in build week.

#include <Servo.h>
#include <SPI.h>
#include <Wire.h>

// ---- Pins (from my schematic) ----
const int MOTOR_PINS[4] = {PA0, PA1, PA2, PA3};   // MOTOR1-4 to ESC
const int VBAT_PIN = PC0;                          // battery sense (10k + 1k divider)
const int IMU_CS = PA4;                            // ICM_CS in schematic
HardwareSerial RC(PB11, PB10);                     // receiver on USART3 (RX, TX)

Servo motor[4];

// Read one byte from an SPI IMU register
uint8_t imuRead(uint8_t reg) {
  digitalWrite(IMU_CS, LOW);
  SPI.transfer(reg | 0x80);
  uint8_t v = SPI.transfer(0x00);
  digitalWrite(IMU_CS, HIGH);
  return v;
}

// Read one byte from an I2C barometer register
uint8_t baroRead(uint8_t addr, uint8_t reg) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(addr, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0;
}

void setup() {
  Serial.begin(115200);
  RC.begin(115200);

  // Motors stay OFF (1000 us) - always remove propellers when testing
  for (int i = 0; i < 4; i++) {
    motor[i].attach(MOTOR_PINS[i]);
    motor[i].writeMicroseconds(1000);
  }

  pinMode(IMU_CS, OUTPUT);
  digitalWrite(IMU_CS, HIGH);

  // Bus pins from my schematic
  SPI.setSCLK(PA5);
  SPI.setMISO(PA6);
  SPI.setMOSI(PA7);
  Wire.setSCL(PB6);
  Wire.setSDA(PB7);
  analogReadResolution(12);

  SPI.begin();
  Wire.begin();
}

void loop() {
  uint8_t imuId = imuRead(0x75);          // WHO_AM_I (MPU6500 should say 0x70)
  uint8_t baroId = baroRead(0x76, 0xD0);  // chip ID (BMP280 should say 0x58)
  float vbat = analogRead(VBAT_PIN) * 3.3f / 4095.0f * 11.0f;  // divider 10k + 1k
  int rcBytes = RC.available();

  Serial.print("IMU id: 0x");  Serial.print(imuId, HEX);
  Serial.print("  Baro id: 0x"); Serial.print(baroId, HEX);
  Serial.print("  Vbat: ");      Serial.print(vbat);
  Serial.print("  RC bytes: ");  Serial.println(rcBytes);

  while (RC.available()) RC.read();       // receiver parsing comes later
  delay(500);
}
