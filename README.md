# Yokai

Yokai is an ESP32-S3 Arduino/PlatformIO controller for a servo-driven prop. It combines two servos, an IR remote, WAV playback from an SD card, and serial-controlled eye movement.

## Hardware

The firmware targets a Freenove ESP32-S3-WROOM board.

| Function | GPIO |
| --- | ---: |
| Main servo | 19 |
| Eyes servo | 20 |
| IR receiver | 11 |
| I2S word select (WS/LRCLK) | 12 |
| I2S data | 13 |
| I2S bit clock (BCK) | 14 |
| SD_MMC clock | 39 |
| SD_MMC command | 38 |
| SD_MMC data 0 | 40 |

The audio output is configured for mono I2S. Servo PWM uses 50 Hz, 12-bit resolution, and pulse widths from 102 to 516.

## Project layout

```text
src/
  animation.*     Keyframe animations
  audio.*         SD card WAV playback and volume control
  config.h        GPIO, PWM, and servo constants
  debug.*         IR-based servo calibration
  irremote.*      IR decoding and button callbacks
  serialreader.*  Serial eye-position input
  servo.*         Servo movement and calibration
  yokai.*         High-level prop actions
  main.cpp        Hardware initialization and main loop
```