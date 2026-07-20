#include <Arduino.h>
#include "servo.h"
#include "potentiometer.h"
#include "utils.h"
#include "animation.h"
#include "calibration.h"
#include "debug.h"
#include "button.h"

void setup() {
  Serial.begin(115200);  

  servoInit();
  potentiometerInit();
  debugInit();
  buttonInit();
}

void loop() {
  debugSwitchUpdate();

  if (getCurrentMode() == MODE_NORMAL) {
    buttonUpdate();
    animationUpdate();
  } else {
    calibrationUpdate();
    debugUpdate();
  }
  
  delay(5);
} 