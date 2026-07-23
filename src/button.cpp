#include <Arduino.h>
#include "button.h"
#include "config.h"
#include "animation.h"
#include "wav.h"
#include "pcm1644m.h"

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
                wavPlay(pcm1644m_wav, pcm1644m_wav_len);
            }
            break;
    }
}