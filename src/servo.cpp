#include <Arduino.h>
#include "servo.h"
#include "config.h"
#include "utils.h"

static float s_minPosition = 0.0;
static float s_maxPosition = 1.0;

void servoInit() {
    int actualFrequency = ledcSetup(SERVO_PWM_CHANNEL, SERVO_PWM_FREQUENCY, SERVO_PWM_RESOLUTION);
    Serial.printf("PWM for servo has been configured, frequency: %i\n", actualFrequency);
    ledcAttachPin(SERVO_PIN, SERVO_PWM_CHANNEL);
    //ledcWrite(SERVO_PWM_CHANNEL, angleToDuty(0));
}

void servoSetLimits(float minPosition, float maxPosition) {
    s_minPosition = clampf(minPosition, 0.0, 1.0);
    s_maxPosition = clampf(maxPosition, s_minPosition, 1.0);
}

void servoSetPosition(float positionMs) {
    Serial.printf("New position for servo: %.2f\n", positionMs);
    ledcWrite(SERVO_PWM_CHANNEL, positionMs);
}