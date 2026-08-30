#pragma once

class Led {
    public:
        Led(uint8_t pin);
    
        void init();

    private:
        const uint8_t pin;
};