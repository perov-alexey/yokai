#include <Arduino.h>
#include "servo.h"

void setup() {
  Serial.begin(115200);  

  servoInit();

  servoSetPosition(1000);
  delay(2000);
  servoSetPosition(2000);
  delay(2000);
  servoSetPosition(3000);
  delay(2000);
  servoSetPosition(4000);
  delay(2000);
}

void loop() {

} 