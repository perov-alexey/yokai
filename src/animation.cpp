#include <Arduino.h>
#include "animation.h"

Animation::Animation(Servo& servo): servo(servo) {

}

void Animation::playWave() {
    startAnimation(waveAnimation, sizeof(waveAnimation) / sizeof(waveAnimation[0]));
}

void Animation::playTest() {
    startAnimation(testAnimation, sizeof(testAnimation) / sizeof(testAnimation[0]));
} 

void Animation::update() {
    if (!playing) {
        return;
    }

    unsigned long now = millis();

    if (now - lastFrameStartTime > currentAnimation[currentFrameNumber].durationMs) {
        if (currentFrameNumber < currentAnimationLength - 1) {
            lastFrameStartTime = now;
            currentFrameNumber++;
            float nextPosition = currentAnimation[currentFrameNumber].position;
            Serial.printf("[Animation] Set new frame: position=%.2f\n", nextPosition);
            servo.setPosition(nextPosition);
        } else {
            playing = false;
        }
    }
}

void Animation::startAnimation(const Keyframe* animation, unsigned long animationLength) {
    playing = true;
    lastFrameStartTime = millis();
    currentAnimation = animation;
    currentAnimationLength = animationLength;
    currentFrameNumber = 0;
}