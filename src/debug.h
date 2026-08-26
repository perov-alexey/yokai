#pragma once

#include "irremote.h"
#include "servo.h"

enum DebugMode
{
    DEBUG_OFF,
    DEBUG_MAIN_MIN,
    DEBUG_MAIN_MAX,
    DEBUG_MAIN_POSITION,
    DEBUG_EYES_MIN,
    DEBUG_EYES_MAX,
    DEBUG_EYES_POSITION
};

class Debug {
    public:
        Debug(IRRemote& irRemote, Servo& mainServo, Servo& eyesServo);
    
        void init();
        DebugMode getCurrentMode();

    private:
        DebugMode currentMode = DEBUG_OFF;
        float lastPosition = 0;

        IRRemote& irRemote;
        Servo& mainServo;
        Servo& eyesServo;

        void updateMode();
        void changeValue(float delta);
        void increaseValue();
        void decreaseValue();
};