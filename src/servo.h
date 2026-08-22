#pragma once

#include <Preferences.h>

class Servo {
    public:
        Servo(int pin);
    
        void init();

        // All values are between 0.0 and 1.0
        void setMinLimit(float newMinAbsolutePosition);
        void setMaxLimit(float newMaxAbsolutePosition);
        void setPosition(float newPosition);

        float getMinLimit();
        float getMaxLimit();
        float getPosition();

    private:
        Preferences preferences;

        const int pin;

        float minAbsolutePosition = 0.0;
        float maxAbsolutePosition = 1.0;
        float position = 0.0;
};