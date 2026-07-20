#include <Arduino.h>
#include "animation.h"
#include "servo.h"

static bool s_playing = false;
static unsigned long s_lastFrameStartTime = 0;
static int currentFrameNumber = 0;

static const Keyframe* s_currentAnimation;
static int s_currentAnimationLength;

static void startAnimation(const Keyframe* animation, int animationLength) {
    s_playing = true;
    s_lastFrameStartTime = millis();
    s_currentAnimation = animation;
    s_currentAnimationLength = animationLength;
    currentFrameNumber = 0;
} 

void animationPlayWave() {
    startAnimation(waveAnimation, sizeof(waveAnimation) / sizeof(waveAnimation[0]));
}

void animationUpdate() {
    if (!s_playing) {
        return;
    }

    unsigned long now = millis();

    if (now - s_lastFrameStartTime > s_currentAnimation[currentFrameNumber].durationMs) {
        if (currentFrameNumber < s_currentAnimationLength - 1) {
            s_lastFrameStartTime = now;
            currentFrameNumber++;
            float nextPosition = s_currentAnimation[currentFrameNumber].position;
            Serial.printf("[Animation] Set new frame: position=%.2f\n", nextPosition);
            servoSetPosition(nextPosition);
        } else {
            s_playing = false;
        }
    }
}