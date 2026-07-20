#include <Arduino.h>
#include "debug.h"
#include "config.h"
#include "utils.h"
#include "potentiometer.h"
#include "servo.h"

static Mode s_currentMode;

static float s_lastPosition = 0;

void debugInit() {
    pinMode(MODE_SWITCH_PIN, INPUT_PULLUP);

    debugSwitchUpdate();
}

void debugUpdate() {
    float posPotValue = round2(potentiometerRead(POT_POSITION));

    if (s_lastPosition != posPotValue) {
        Serial.printf("[Debug] Position potentiometer value changed, old value = %.2f\t\tnew value =  %.2f\n", s_lastPosition, posPotValue);
        servoSetPosition(posPotValue);
        s_lastPosition = round2(posPotValue);
    }
}

void debugSwitchUpdate() {
    s_currentMode = digitalRead(MODE_SWITCH_PIN) ? MODE_NORMAL : MODE_DEBUG;
}

Mode getCurrentMode() {
    return s_currentMode;
}