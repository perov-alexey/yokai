#include <Arduino.h>
#include "servo.h"
#include "potentiometer.h"
#include "utils.h"
#include "animation.h"

static float s_lastPositionPotValue = 0;
static float s_lastMinPotValue = 0;
static float s_lastMaxPotValue = 0;

void setup() {
  Serial.begin(115200);  

  servoInit();
  potentiometerInit();

  animationPlayWave();
}

void loop() {
  // float posPotValue = potentiometerRead(POT_POSITION);
  // float minPotValue = potentiometerRead(POT_MIN);
  // float maxPotValue = potentiometerRead(POT_MAX);
  
  // if (posPotValue != s_lastPositionPotValue) {
  //   servoSetPosition(posPotValue);
  //   s_lastPositionPotValue = posPotValue;
  // }

  // if (minPotValue != s_lastMinPotValue || maxPotValue != s_lastMaxPotValue) {
  //   servoSetLimits(minPotValue, maxPotValue);
  //   s_lastMinPotValue = minPotValue;
  //   s_lastMaxPotValue = maxPotValue;
  // }

  animationUpdate();

  delay(15);
} 