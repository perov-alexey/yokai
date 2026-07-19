#include <Arduino.h>
#include "servo.h"
#include "config.h"
#include "utils.h"

static float s_minAbsolutePosition = 0.0;
static float s_maxAbsolutePosition = 1.0;

void servoInit() {
    int actualFrequency = ledcSetup(SERVO_PWM_CHANNEL, SERVO_PWM_FREQUENCY, SERVO_PWM_RESOLUTION);
    Serial.printf("PWM for servo has been configured, frequency: %i\n", actualFrequency);
    ledcAttachPin(SERVO_PIN, SERVO_PWM_CHANNEL);
    //ledcWrite(SERVO_PWM_CHANNEL, angleToDuty(0));
}

void servoSetLimits(float minAbsolutePosition, float maxAbsolutePosition) {
    s_minAbsolutePosition = clampf(minAbsolutePosition, 0.0, 1.0);
    s_maxAbsolutePosition = clampf(maxAbsolutePosition, s_minAbsolutePosition, 1.0);
}

void servoSetPosition(float position) {
    //Serial.printf("New position for servo: %i\n", duty);
    position = clampf(position, 0.0, 1.0);
    float absolutePosition = mapf(position, 0.0, 1.0, s_minAbsolutePosition, s_maxAbsolutePosition);
    int targetPulseWidth = mapf(absolutePosition, 0.0, 1.0, SERVO_MIN_PULSE_WIDTH, SERVO_MAX_PULSE_WIDTH); 
    ledcWrite(SERVO_PWM_CHANNEL, targetPulseWidth);
}