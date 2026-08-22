#include <Arduino.h>
#include "debug.h"

Debug::Debug(IRRemote& irRemote, Servo& servo): irRemote(irRemote), servo(servo) {

}

void Debug::init() {
    irRemote.onTestButtonPress([this]() {
        this->updateMode();
    });
    irRemote.onNextButtonPress([this]() {
        this->increaseValue();
    });
    irRemote.onPreviousButtonPress([this]() {
        this->decreaseValue();
    });
}

DebugMode Debug::getCurrentMode() {
    return currentMode;
}

void Debug::updateMode() {
    switch (currentMode) {
        case DEBUG_OFF:
            currentMode = DEBUG_MIN;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MIN");
            break;

        case DEBUG_MIN:
            currentMode = DEBUG_MAX;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MAX");
            break;

        case DEBUG_MAX:
            currentMode = DEBUG_POSITION;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_POSITION");
            break;

        case DEBUG_POSITION:
            currentMode = DEBUG_OFF;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_OFF");
            break;
        
        default:
            Serial.println("[DEBUG] Next mode nadler is missing");
            break;
    }
}

void Debug::changeValue(float delta) {
    switch (currentMode) {
        case DEBUG_MIN:
            servo.setMinLimit(servo.getMinLimit() + delta);
            break;
        case DEBUG_MAX:
            servo.setMaxLimit(servo.getMaxLimit() + delta);
            break;
        case DEBUG_POSITION:
            servo.setPosition(servo.getPosition() + delta);
            break;
        default:
            Serial.println("[DEBUG] No value change applied for current debug mode");
            break;
    }
}

void Debug::increaseValue() {
    changeValue(0.01);
}

void Debug::decreaseValue() {
    changeValue(-0.01);
}