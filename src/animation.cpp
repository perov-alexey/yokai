#include <Arduino.h>
#include "animation.h"
#include "config.h"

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

    if (now >= nextAbsoluteKeyframeTime) {
        if (currentFrameNumber < currentAnimationLength - 1) {
            currentFrameNumber++;
            previousKeyframe = currentKeyframe;
            currentKeyframe = &currentAnimation[currentFrameNumber];
            
            playKeyframe();
        } else {
            playing = false;
        }
    }
}

void Animation::startAnimation(const Keyframe* animation, unsigned long animationLength) {
    playing = true;
    
    currentAnimation = animation;
    currentAnimationLength = animationLength;
    nextAbsoluteKeyframeTime = millis();
    
    currentFrameNumber = 0;
    currentKeyframe = currentKeyframe = &currentAnimation[currentFrameNumber];
    previousKeyframe = nullptr;

    playKeyframe();
}

float Animation::calculateSpeed(float lastPosition, float newPosition, unsigned long duration) {
    float distance = abs(lastPosition - newPosition);
    unsigned long framesRequired = duration / FRAME_DELAY;
    float speed = distance / framesRequired;

    Serial.printf("[Animation] Distance - %.2f; Frames required - %i; Speed - %.5f\n", distance, framesRequired, speed);
    
    return speed;
}

void Animation::playKeyframe() {
    unsigned long keyframeGap = currentFrameNumber == 0 ? currentKeyframe->timeMs : currentKeyframe->timeMs - previousKeyframe->timeMs;
    
    nextAbsoluteKeyframeTime += keyframeGap;
    
    Serial.printf("[Animation] Set new frame: position=%.2f\n", currentKeyframe->position);
    servo.moveTo(currentKeyframe->position, calculateSpeed(servo.getPosition(), currentKeyframe->position, keyframeGap));
}