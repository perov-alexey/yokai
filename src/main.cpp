#include <Arduino.h>
#include "servo.h"
#include "animation.h"
#include "debug.h"
#include "audio.h"
#include "irremote.h"
#include "yokai.h"
#include "serialreader.h"

Servo servo(SERVO_PIN);
IRRemote irRemote(IRREMOTE_PIN);

Animation animation(servo);
Audio audio(AUDIO_BCK_PIN, AUDIO_WS_PIN, AUDIO_DATA_PIN, irRemote);
Debug debug(irRemote, servo);
SerialReader serialReader(servo);

Yokai yokai(animation, audio, irRemote);

void setup() {
  Serial.begin(115200);  
  
  servo.init();
  irRemote.init();
  audio.init();
  debug.init();
  yokai.init();
}

void loop() {
  irRemote.update();
  animation.update();
  audio.update();
  serialReader.update();
  servo.update();

  delay(FRAME_DELAY);
} 