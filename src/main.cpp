#include <Arduino.h>
#include "servo.h"
#include "potentiometer.h"
#include "utils.h"
#include "animation.h"
#include "calibration.h"

void setup() {
  Serial.begin(115200);  

  servoInit();
  potentiometerInit();
}

void loop() {
  animationUpdate();
  calibrationUpdate();

  delay(15);
} 