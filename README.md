# sonic-animation-test

ESP32 + SSD1306 OLED animation sketch that morphs Dr. Eggman into Sonic (winner pose).

## Wiring

- OLED `SCL` -> ESP32 `D22`
- OLED `SDA` -> ESP32 `D21`
- OLED `VCC` -> `3V3`
- OLED `GND` -> `GND`

## Run

1. Install libraries in Arduino IDE / PlatformIO:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
2. Open `/home/runner/work/sonic-animation-test/sonic-animation-test/eggman_to_sonic_oled.ino`
3. Select your ESP32 board and upload.

The sketch uses I2C address `0x3C` and plays a looping Eggman-to-Sonic victory animation.
