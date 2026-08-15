#include <Arduino.h>
#include "debug.h"
#include "config.h"
#include "utils.h"
#include "servo.h"
#include "irremote.h"

static DebugMode s_currentMode = DEBUG_OFF;

static float s_lastPosition = 0;

void updateMode() {
    switch (s_currentMode) {
        case DEBUG_OFF:
            s_currentMode = DEBUG_MIN;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MIN");
            break;

        case DEBUG_MIN:
            s_currentMode = DEBUG_MAX;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MAX");
            break;

        case DEBUG_MAX:
            s_currentMode = DEBUG_POSITION;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_POSITION");
            break;

        case DEBUG_POSITION:
            s_currentMode = DEBUG_OFF;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_OFF");
            break;
        
        default:
            Serial.println("[DEBUG] Next mode nadler is missing");
            break;
    }
}

void changeValue(float delta) {
    switch (s_currentMode) {
        case DEBUG_MIN:
            servoSetMinLimit(servoGetMinLimit() + delta);
            break;
        case DEBUG_MAX:
            servoSetMaxLimit(servoGetMaxLimit() + delta);
            break;
        case DEBUG_POSITION:
            servoSetPosition(servoGetPosition() + delta);
            break;
        default:
            Serial.println("[DEBUG] No value change applied for current debug mode");
            break;
    }
}

void increaseValue() {
    changeValue(0.01);
}

void decreaseValue() {
    changeValue(-0.01);
}

void debugInit() {
    irremoteOnTestButtonPress(updateMode);
    irremoteOnNextButtonPress(increaseValue);
    irremoteOnPreviousButtonPress(decreaseValue);
}

DebugMode debugGetCurrentMode() {
    return s_currentMode;
}