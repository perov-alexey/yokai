#pragma once

#include "servo.h" 

struct Keyframe {
    float position;
    long durationMs;
};

const Keyframe waveAnimation[] = {
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
};

class Animation {
    public:
        Animation(Servo& servo);
    
        void playWave();
        void update();

    private:
        bool playing = false;
        
        Servo& servo;

        unsigned long currentFrameNumber = 0;
        unsigned long lastFrameStartTime = 0;
        
        const Keyframe* currentAnimation;
        unsigned long currentAnimationLength;

        void startAnimation(const Keyframe* animation, unsigned long animationLength);
};