# Skyline firmware

First version of the flight controller firmware (`skyline_fc.ino`).
Runs on the STM32F722 with the Arduino framework (STM32duino).

Currently it checks that the IMU (SPI) and barometer (I2C) respond, reads battery
voltage and receiver data, and keeps the 4 motors off for safety.

Next (build week): read gyro data, add stabilization, and parse the receiver protocol.
