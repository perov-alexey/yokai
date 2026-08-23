#pragma once

#include <Preferences.h>

class Servo {
    public:
        Servo(int pin);
    
        void init();
        void update();

        // All values are between 0.0 and 1.0
        void setMinLimit(float newMinAbsolutePosition);
        void setMaxLimit(float newMaxAbsolutePosition);
        void setPosition(float newPosition);
        void moveTo(float target, float speed);

        float getMinLimit();
        float getMaxLimit();
        float getPosition();

    private:
        Preferences preferences;

        const int pin;

        float minAbsolutePosition = 0.0;
        float maxAbsolutePosition = 1.0;
        float position = 0.0;

        float moveTarget = -1;
        // Relative units per frame (e.g. with speed = 0.1, servo will be moved from 0 to 1 in 10 frames)
        float moveSpeed = -1;
};