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

        unsigned long currentKeyframeNumber;
        const Keyframe* currentKeyframe;
        unsigned long currentKeyframeStartTime;
        float previousKeyframePosition;
        
        const Keyframe* currentAnimation;
        unsigned long currentAnimationLength;
        unsigned long currentAnimationStartTime;

        void startAnimation(const Keyframe* animation, unsigned long animationLength);
        void playKeyframe();
        float interpolate(float x, float x1, float y1, float x2, float y2);
};