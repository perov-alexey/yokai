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

    if (now >= currentAnimationStartTime + currentKeyframe->timeMs) {
        if (currentKeyframeNumber < currentAnimationLength - 1) {
            currentKeyframeNumber++;
            previousKeyframePosition = currentKeyframe->position;
            currentKeyframe = &currentAnimation[currentKeyframeNumber];
            currentKeyframeStartTime = now;  
        } else {
            playing = false;
        }
    }

    playKeyframe();
}

void Animation::startAnimation(const Keyframe* animation, unsigned long animationLength) {
    playing = true;

    unsigned long now = millis();

    currentAnimation = animation;
    currentAnimationLength = animationLength;
    currentAnimationStartTime = now;
    
    currentKeyframeNumber = 0;
    currentKeyframe = &currentAnimation[0];
    currentKeyframeStartTime = now;  
    previousKeyframePosition = servo.getPosition();
}

void Animation::playKeyframe() {
    unsigned long now = millis();

    unsigned long currentKeyframeEndTime = currentAnimationStartTime + currentKeyframe->timeMs;
    float currentKeyframePosition = currentKeyframe->position;

    servo.setPosition(interpolate(now, currentKeyframeStartTime, previousKeyframePosition, currentKeyframeEndTime, currentKeyframePosition));  
}

float Animation::interpolate(float x, float x1, float y1, float x2, float y2)
{
    return y1 + (x - x1) * (y2 - y1) / (x2 - x1);
}