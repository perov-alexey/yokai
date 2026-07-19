#include <Arduino.h>

const int BUTTON_PIN = 13;

const int LEDC_CHANNEL = 0;
const int LEDC_FREQUENCY = 50;
const int LEDC_DUTY_RESOLUTION = 12;
const int SERVO_PIN = 19;

const float SERVO_MIN_MS = 0.5;
const float SERVO_MAX_MS = 2.4;

const float SERVO_MOVEMENT_DELAY = 5;

const float LEDC_PULSE_WIDTH_MS = 1 * 1000 / LEDC_FREQUENCY;
const int LEDC_MAX_DUTY = (1 << LEDC_DUTY_RESOLUTION) - 1;

float mapf(float value, float inMin, float inMax, float outMin, float outMax) {
    return (value - inMin) * (outMax - outMin) / (inMax - inMin) + outMin;
}

int angleToDuty(int angle) {
  float pulseWidthMs = mapf(angle, 0, 180, SERVO_MIN_MS, SERVO_MAX_MS);
  return mapf(pulseWidthMs, 0, LEDC_PULSE_WIDTH_MS, 0, LEDC_MAX_DUTY);
}

void setup() {
  Serial.begin(115200);  

  int actualFrequency = ledcSetup(LEDC_CHANNEL, LEDC_FREQUENCY, LEDC_DUTY_RESOLUTION);
  Serial.printf("PWM frequency: %i\n", actualFrequency);
  ledcAttachPin(SERVO_PIN, LEDC_CHANNEL);
  ledcWrite(LEDC_CHANNEL, angleToDuty(0));

  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

enum ButtonState {
  NOT_PRESSED,
  PRESSED
};

enum ServoState {
  STOPPED,
  MOVING
};

ButtonState buttonState = NOT_PRESSED;
ServoState servoState = STOPPED;

int servoAngle = 0;
unsigned long lastServoMoveTime = 0;
int servoAngleIncrement = 5;
bool returned = false;

void handleButton() {
  switch (buttonState) {
    case NOT_PRESSED:
      if (digitalRead(BUTTON_PIN) == LOW && servoState != MOVING) {
        Serial.println("Button pressed, starting animation!");
        servoState = MOVING;
        buttonState = PRESSED;
      }
      break;
    case PRESSED:
      if (digitalRead(BUTTON_PIN) == HIGH) {
        Serial.println("Button unpressed");
        buttonState = NOT_PRESSED;
      }
      break;
  }
}

void handleServo() {
  unsigned long now = millis();
  unsigned long timePassedSinceLastServoMove = now - lastServoMoveTime;
  switch (servoState) {
    case MOVING:
      ledcWrite(LEDC_CHANNEL, angleToDuty(180));
      delay(1000);
      ledcWrite(LEDC_CHANNEL, angleToDuty(0));
      delay(1000);
      servoState = STOPPED;
  }
}

void loop() {
  handleButton();
  handleServo();
} 