#include <Arduino.h>
#include "led.h"

Led::Led(uint8_t pin): pin(pin) {

}

void Led::init() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, HIGH);   
}