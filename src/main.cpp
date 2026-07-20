#include <Arduino.h>
#include "servo.h"
#include "potentiometer.h"
#include "utils.h"
#include "animation.h"
#include "calibration.h"
#include "debug.h"

void setup() {
  Serial.begin(115200);  

  servoInit();
  potentiometerInit();
  debugInit();
}

void loop() {
  calibrationUpdate();
  debugSwitchUpdate();

  if (getCurrentMode() == MODE_NORMAL) {
    animationUpdate();
  } else {
    debugUpdate();
  }
  
  delay(100);
} 