#include <Arduino.h>
#include "servo.h"
#include "potentiometer.h"
#include "utils.h"
#include "animation.h"
#include "calibration.h"
#include "debug.h"
#include "button.h"
#include "audio.h"

void setup() {
  Serial.begin(115200);  

  servoInit();
  potentiometerInit();
  debugInit();
  buttonInit();
  audioInit();
}

void loop() {
  debugSwitchUpdate();

  if (getCurrentMode() == MODE_NORMAL) {
    buttonUpdate();
    animationUpdate();
    audioUpdate();
  // } else {
  //   // calibrationUpdate();
  //   // debugUpdate();
  }
  
  delay(5);
} 