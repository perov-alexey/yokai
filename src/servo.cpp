#include <Arduino.h>
#include "servo.h"
#include "config.h"
#include "utils.h"

Servo::Servo(int pin): pin(pin) {

}

void Servo::init() {
    bool success = ledcAttachChannel(pin, SERVO_PWM_FREQUENCY, SERVO_PWM_RESOLUTION, SERVO_PWM_CHANNEL);
    
    if (!success) {
        Serial.println("[SERVO] Failed to configure servo PWM");
    }

    preferences.begin("servo", true);
    float servoInitialMinLimit = preferences.getFloat("servoMinLimit", 0.0);
    float servoInitialMaxLimit = preferences.getFloat("servoMaxLimit", 1.0);
    preferences.end();

    setMinLimit(servoInitialMinLimit);
    setMaxLimit(servoInitialMaxLimit);

    setPosition(0.0);
}

void Servo::update() {
    if (moveTarget >= 0 && moveSpeed >=0) {
        float currentPosition = getPosition();

        if (abs(moveTarget - currentPosition) < moveSpeed) {
            // Close enough to target, movement finished
            moveTarget = -1;
            moveSpeed = -1;
        } else if (moveTarget > currentPosition) {
            setPosition(currentPosition + moveSpeed);
        } else if (moveTarget < currentPosition) {
            setPosition(currentPosition - moveSpeed);
        }
        
    }
}

void Servo::setMinLimit(float newMinAbsolutePosition) {
    minAbsolutePosition = clampf(newMinAbsolutePosition, 0.0, 1.0);
    
    preferences.begin("servo", false);
    preferences.putFloat("servoMinLimit", minAbsolutePosition);
    preferences.end();
    
    setPosition(position);
}

void Servo::setMaxLimit(float newMaxAbsolutePosition) {
    maxAbsolutePosition = clampf(newMaxAbsolutePosition, minAbsolutePosition, 1.0);
    
    preferences.begin("servo", false);
    preferences.putFloat("servoMaxLimit", maxAbsolutePosition);
    preferences.end();
    
    setPosition(position);
}

void Servo::setPosition(float newPosition) {
    Serial.printf("[SERVO] Command to change position received: %.2f\n", newPosition);
    
    position = clampf(newPosition, 0.0, 1.0);

    float absolutePosition = mapf(position, 0.0, 1.0, minAbsolutePosition, maxAbsolutePosition);
    int targetPulseWidth = mapf(absolutePosition, 0.0, 1.0, SERVO_MIN_PULSE_WIDTH, SERVO_MAX_PULSE_WIDTH); 
    ledcWrite(pin, targetPulseWidth);

    Serial.printf("[SERVO] Actual position set to: %.2f\n", position);
}

void Servo::moveTo(float target, float speed) {
    moveTarget = clampf(target, 0, 1);
    moveSpeed = clampf(speed, 0, 1);
}

float Servo::getMinLimit() {
    return minAbsolutePosition;
}

float Servo::getMaxLimit() {
    return maxAbsolutePosition;
}

float Servo::getPosition() {
    return position;
}