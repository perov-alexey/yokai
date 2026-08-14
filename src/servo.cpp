#include <Arduino.h>
#include <Preferences.h>
#include "servo.h"
#include "config.h"
#include "utils.h"

Preferences preferences;

static float s_minAbsolutePosition = 0.0;
static float s_maxAbsolutePosition = 1.0;
static float s_position = 0.0;

void servoSetPosition(float position) {
    Serial.printf("[SERVO] Command to change position received: %.2f\n", position);
    
    position = clampf(position, 0.0, 1.0);
    s_position = position;
    float absolutePosition = mapf(position, 0.0, 1.0, s_minAbsolutePosition, s_maxAbsolutePosition);
    int targetPulseWidth = mapf(absolutePosition, 0.0, 1.0, SERVO_MIN_PULSE_WIDTH, SERVO_MAX_PULSE_WIDTH); 
    ledcWrite(SERVO_PWM_CHANNEL, targetPulseWidth);

    Serial.printf("[SERVO] Actual position set to: %.2f\n", position);
}

void servoSetMinLimit(float minAbsolutePosition) {
    s_minAbsolutePosition = clampf(minAbsolutePosition, 0.0, 1.0);
    
    preferences.begin("servo", false);
    preferences.putFloat("servoMinLimit", s_minAbsolutePosition);
    preferences.end();
    
    servoSetPosition(s_position);
}

void servoSetMaxLimit(float maxAbsolutePosition) {
    s_maxAbsolutePosition = clampf(maxAbsolutePosition, s_minAbsolutePosition, 1.0);
    
    preferences.begin("servo", false);
    preferences.putFloat("servoMaxLimit", s_maxAbsolutePosition);
    preferences.end();
    
    servoSetPosition(s_position);
}

void servoInit() {
    int actualFrequency = ledcSetup(SERVO_PWM_CHANNEL, SERVO_PWM_FREQUENCY, SERVO_PWM_RESOLUTION);
    Serial.printf("PWM for servo has been configured, frequency: %i\n", actualFrequency);
    ledcAttachPin(SERVO_PIN, SERVO_PWM_CHANNEL);

    preferences.begin("servo", true);
    float servoInitialMinLimit = preferences.getFloat("servoMinLimit", 0.0);
    float servoInitialMaxLimit = preferences.getFloat("servoMaxLimit", 1.0);
    preferences.end();

    servoSetMinLimit(servoInitialMinLimit);
    servoSetMaxLimit(servoInitialMaxLimit);

    servoSetPosition(0.0);
}

float servoGetMinLimit() {
    return s_minAbsolutePosition;
}

float servoGetMaxLimit() {
    return s_maxAbsolutePosition;
}

float servoGetPosition() {
    return s_position;
}