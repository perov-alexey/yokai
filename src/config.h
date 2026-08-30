#pragma once

constexpr int FRAME_DELAY = 5;

// ---------------- GPIO ----------------
constexpr int MAIN_SERVO_PIN = 19;
constexpr int EYES_SERVO_PIN = 20;
constexpr int EYES_LED_PIN = 3;
constexpr int AUDIO_WS_PIN  = 12;
constexpr int AUDIO_DATA_PIN = 13;
constexpr int AUDIO_BCK_PIN = 14;
constexpr int IRREMOTE_PIN = 11;
constexpr int SD_CLK = 39;
constexpr int SD_CMD = 38;
constexpr int SD_D0  = 40;

// ---------------- PWM ----------------
constexpr int SERVO_MAIN_PWM_CHANNEL = 0;
constexpr int SERVO_EYES_PWM_CHANNEL = 1;
constexpr int SERVO_PWM_FREQUENCY = 50;
constexpr int SERVO_PWM_RESOLUTION = 12;

// ---------------- SERVO ----------------
constexpr float SERVO_MIN_PULSE_WIDTH = 102;
constexpr float SERVO_MAX_PULSE_WIDTH = 516;