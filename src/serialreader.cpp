#include <Arduino.h>
#include "serialreader.h"

SerialReader::SerialReader(Servo& eyesServo): eyesServo(eyesServo) {

}

void SerialReader::update() {
      if (Serial.available()) {
        String line = Serial.readStringUntil('\n');
        line.trim();

        int start = 0;
        minDistanceToLastTrackedPosition = 1;
        float nextPosition = 0;

        while (start < line.length()) {
            int separator = line.indexOf(';', start);

            if (separator == -1)
                separator = line.length();

            float value = line.substring(start, separator).toFloat();
            float distanceToLastTrackedPosition = abs(value - lastTrackedPosition);
            
            if (distanceToLastTrackedPosition < minDistanceToLastTrackedPosition) {
                minDistanceToLastTrackedPosition = distanceToLastTrackedPosition;
                nextPosition = value;
            }

            start = separator + 1;
        }

        lastTrackedPosition = nextPosition;
        eyesServo.moveTo(lastTrackedPosition, 0.002);
    }
}