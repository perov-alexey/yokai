#include <Arduino.h>
#include "potentiometer.h"
#include "config.h"
#include "utils.h"
#include "servo.h"

constexpr int POT_MIN_VALUE = 0;
constexpr int POT_MAX_VALUE = 4095;

void potentiometerInit() {
    // pinMode(POT_MIN_PIN, INPUT);
    // pinMode(POT_MAX_PIN, INPUT);
    // pinMode(POT_POSITION_PIN, INPUT);
    // float minPotValue = potentiometerRead(POT_MIN);
    // float maxPotValue = potentiometerRead(POT_MAX);

    // servoSetLimits(minPotValue, maxPotValue);
}

int getPinByPotentiometer(Potentiometer pot) {
    switch (pot) {
        case POT_MIN:
            return POT_MIN_PIN;
            break;
        case POT_MAX:
            return POT_MAX_PIN;
            break;
        case POT_POSITION:
            return POT_POSITION_PIN;
            break;
    }
}

int potentiometerReadRaw(Potentiometer pot) {
    int pin = getPinByPotentiometer(pot);
    return analogRead(pin);
}

float potentiometerRead(Potentiometer pot) {
    int pin = getPinByPotentiometer(pot);
    int rawValue = analogRead(pin);
    return mapf(rawValue, POT_MIN_VALUE, POT_MAX_VALUE, 0.0, 1.0);
}