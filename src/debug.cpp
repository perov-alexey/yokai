#include <Arduino.h>
#include "debug.h"

Debug::Debug(IRRemote& irRemote, Servo& mainServo, Servo& eyesServo): irRemote(irRemote), mainServo(mainServo), eyesServo(eyesServo) {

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
            currentMode = DEBUG_MAIN_MIN;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MAIN_MIN");
            break;

        case DEBUG_MAIN_MIN:
            currentMode = DEBUG_MAIN_MAX;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MAIN_MAX");
            break;

        case DEBUG_MAIN_MAX:
            currentMode = DEBUG_MAIN_POSITION;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_MAIN_POSITION");
            break;

        case DEBUG_MAIN_POSITION:
            currentMode = DEBUG_EYES_MIN;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_EYES_MIN");
            break;

        case DEBUG_EYES_MIN:
            currentMode = DEBUG_EYES_MAX;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_EYES_MAX");
            break;

        case DEBUG_EYES_MAX:
            currentMode = DEBUG_EYES_POSITION;
            Serial.println("[DEBUG] Mode has been updated, new mode is DEBUG_EYES_POSITION");
            break;

        case DEBUG_EYES_POSITION:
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
        case DEBUG_MAIN_MIN:
            mainServo.setMinLimit(mainServo.getMinLimit() + delta);
            break;
        case DEBUG_MAIN_MAX:
            mainServo.setMaxLimit(mainServo.getMaxLimit() + delta);
            break;
        case DEBUG_MAIN_POSITION:
            mainServo.setPosition(mainServo.getPosition() + delta);
            break;
        case DEBUG_EYES_MIN:
            eyesServo.setMinLimit(eyesServo.getMinLimit() + delta);
            break;
        case DEBUG_EYES_MAX:
            eyesServo.setMaxLimit(eyesServo.getMaxLimit() + delta);
            break;
        case DEBUG_EYES_POSITION:
            eyesServo.setPosition(eyesServo.getPosition() + delta);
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