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

const Keyframe testAnimation[] = {
    {0.0f, 200},
    {0.1f, 200},
    {0.2f, 200},
    {0.3f, 200},
    {0.4f, 200},
    {0.5f, 200},
    {0.6f, 200},
    {0.7f, 200},
    {0.8f, 200},
    {0.9f, 200},
    {1.0f, 200},
    {0.9f, 200},
    {0.8f, 200},
    {0.7f, 200},
    {0.6f, 200},
    {0.5f, 200},
    {0.4f, 200},
    {0.3f, 200},
    {0.2f, 200},
    {0.1f, 200},
    {0.0f, 200},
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

        unsigned long currentFrameNumber = 0;
        unsigned long lastFrameStartTime = 0;
        
        const Keyframe* currentAnimation;
        unsigned long currentAnimationLength;

        void startAnimation(const Keyframe* animation, unsigned long animationLength);
};