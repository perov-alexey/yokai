#include <Arduino.h>
#include "servo.h"
#include "animation.h"
#include "debug.h"
#include "audio.h"
#include "irremote.h"
#include "yokai.h"
#include "serialreader.h"
#include "led.h"

Servo mainServo("mainServo", MAIN_SERVO_PIN, SERVO_MAIN_PWM_CHANNEL);
Servo eyesServo("eyesServo", EYES_SERVO_PIN, SERVO_EYES_PWM_CHANNEL);
Led eyesLed(EYES_LED_PIN);
IRRemote irRemote(IRREMOTE_PIN);

Animation animation(mainServo);
Audio audio(AUDIO_BCK_PIN, AUDIO_WS_PIN, AUDIO_DATA_PIN, irRemote);
Debug debug(irRemote, mainServo, eyesServo);
SerialReader serialReader(eyesServo);

Yokai yokai(animation, audio, irRemote);

void setup() {
  Serial.begin(115200);  
  
  mainServo.init();
  eyesServo.init();
  eyesLed.init();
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
  mainServo.update();
  eyesServo.update();

  delay(FRAME_DELAY);
} 