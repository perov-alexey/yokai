#pragma once

// ---------------- GPIO ----------------
constexpr int SERVO_PIN = 19;
constexpr int AUDIO_MCK_PIN  = 1;
constexpr int AUDIO_WS_PIN  = 15;
constexpr int AUDIO_DATA_PIN = 16;
constexpr int AUDIO_BCK_PIN = 17;
constexpr int IRREMOTE_PIN = 11;

// ---------------- PWM ----------------
constexpr int SERVO_PWM_CHANNEL = 0;
constexpr int SERVO_PWM_FREQUENCY = 50;
constexpr int SERVO_PWM_RESOLUTION = 12;

// ---------------- SERVO ----------------
constexpr float SERVO_MIN_PULSE_WIDTH = 102;
constexpr float SERVO_MAX_PULSE_WIDTH = 516;