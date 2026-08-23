#pragma once

#include "servo.h"

class SerialReader {
    public:
        SerialReader(Servo& eyesServo);
        void update();
        
    private:
        Servo& eyesServo;
        float lastTrackedPosition;
        float minDistanceToLastTrackedPosition = 0;
};