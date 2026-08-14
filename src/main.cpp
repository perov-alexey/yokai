#include <Arduino.h>
#include "servo.h"
#include "utils.h"
#include "animation.h"
#include "debug.h"
#include "audio.h"
#include "irremote.h"
#include "yokai.h"

void setup() {
  Serial.begin(115200);  

  irremoteInit();
  servoInit();
  debugInit();
  audioInit();
  yokaiInit();
}

void loop() {
  irremoteUpdate();
  animationUpdate();
  audioUpdate();
  delay(5);
} 