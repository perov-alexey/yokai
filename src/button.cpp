#include <Arduino.h>
#include "button.h"
#include "config.h"
#include "animation.h"

enum State {
  PRESSED,
  NOT_PRESSED
};

State state = NOT_PRESSED;

void buttonInit() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void buttonUpdate() {
    switch (state) {
        case PRESSED:
            if (digitalRead(BUTTON_PIN)) {
                Serial.println("[Button] Un-pressed");
                state = NOT_PRESSED;
            }
            break;
        case NOT_PRESSED:
            if (!digitalRead(BUTTON_PIN)) {
                Serial.println("[Button] Pressed");
                state = PRESSED;

                animationPlayWave();
            }
            break;
    }
}