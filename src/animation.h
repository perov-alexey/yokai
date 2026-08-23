#pragma once

#include "servo.h" 

struct Keyframe {
    long timeMs;
    float position;
};

const Keyframe waveAnimation[] = {
    {1000, 1.0f},
    {2000, 0.0f},
    {3000, 1.0f},
    {4000, 0.0f},
    {5000, 1.0f},
    {6000, 0.0f}
};

const Keyframe testAnimation[] = {
    {1000, 1.0f},
    {2000, 0.0f}
};

class Animation {
    public:
        Animation(Servo& servo);
    
        void playWave();
        void playTest();
        void update();

    private:
        bool playing = false;
        
        Servo& servo;

        unsigned long currentFrameNumber;
        unsigned long nextAbsoluteKeyframeTime;
        const Keyframe* previousKeyframe;
        const Keyframe* currentKeyframe;
        
        const Keyframe* currentAnimation;
        unsigned long currentAnimationLength;

        void startAnimation(const Keyframe* animation, unsigned long animationLength);
        float calculateSpeed(float lastPosition, float newPosition, unsigned long duration);
        void playKeyframe();
};