#pragma once

#include "irremote.h"
#include "servo.h"

enum DebugMode
{
    DEBUG_OFF,
    DEBUG_MIN,
    DEBUG_MAX,
    DEBUG_POSITION
};

class Debug {
    public:
        Debug(IRRemote& irRemote, Servo& servo);
    
        void init();
        DebugMode getCurrentMode();

    private:
        DebugMode currentMode = DEBUG_OFF;
        float lastPosition = 0;

        IRRemote& irRemote;
        Servo& servo;

        void updateMode();
        void changeValue(float delta);
        void increaseValue();
        void decreaseValue();
};