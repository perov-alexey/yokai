#include <Arduino.h>
#include "calibration.h"
#include "servo.h"
#include "potentiometer.h"
#include "utils.h"

static float s_lastPosition = 0;
static float s_lastMinPotValue = 0;
static float s_lastMaxPotValue = 0;

void calibrationUpdate() {
    float minPotValue = round2(potentiometerRead(POT_MIN));
    float maxPotValue = round2(potentiometerRead(POT_MAX));
    float posPotValue = round2(potentiometerRead(POT_POSITION));

    if (s_lastPosition != posPotValue) {
        Serial.printf("[Calibration] Position potentiometer value changed, old value = %.2f\t\tnew value =  %.2f\n", s_lastPosition, posPotValue);
        servoSetPosition(posPotValue);
        s_lastPosition = round2(posPotValue);
    }

    if (minPotValue != s_lastMinPotValue || maxPotValue != s_lastMaxPotValue) {
        Serial.printf("[Calibration] Limit potentiometer value changed, old min value = %.2f\t\told max value =  %.2f\t\tnew min value =  %.2f\t\tnew max value =  %.2f\n", 
            s_lastMinPotValue, s_lastMaxPotValue, minPotValue, maxPotValue);
        servoSetLimits(minPotValue, maxPotValue);
        servoSetPosition(posPotValue);
        s_lastMinPotValue = round2(minPotValue);
        s_lastMaxPotValue = round2(maxPotValue);
    }
}