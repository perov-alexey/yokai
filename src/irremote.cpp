#include <Arduino.h>
#include "irremote.h"

static uint64_t s_lastButton;

constexpr uint64_t ON_BUTTON = 0x00FFA25DULL;
constexpr uint64_t TEST_BUTTON = 0x00FF22DDULL;
constexpr uint64_t PLUS_BUTTON = 0x00FF02FDULL;
constexpr uint64_t MINUS_BUTTON = 0x00FF9867ULL;
constexpr uint64_t PLAY_BUTTON = 0x00FFA857ULL;
constexpr uint64_t NEXT_BUTTON = 0x00FF906FULL;
constexpr uint64_t PREVIOUS_BUTTON = 0x00FFE01FULL;
constexpr uint64_t ONE_BUTTON = 0x00FF30CFULL;

constexpr uint64_t BUTTON_HOLD = 0xFFFFFFFFFFFFFFFFULL;

IRRemote::IRRemote(int irRemotePin): irrecv(irRemotePin) {
}

void IRRemote::init() {
    irrecv.enableIRIn();
}

void IRRemote::update() {
    if (irrecv.decode(&results)) {
        uint64_t signal = results.value;

        if (signal != BUTTON_HOLD) {
            s_lastButton = signal;
        }
        
        Serial.printf("IR: 0x%08X\n", signal);
        processSignal(signal);

        irrecv.resume();
    }
}

void IRRemote::processSignal(uint64_t signal) {
    if (signal == BUTTON_HOLD) {
        signal = s_lastButton;
    }
    
    switch (signal) {
        case TEST_BUTTON:
            testButtonPressHandler();
            break;
        
        case PLUS_BUTTON:
            plusButtonPressHandler();
            break;
        
        case MINUS_BUTTON:
            minusButtonPressHandler();
            break;

        case PLAY_BUTTON:
            playButtonPressHandler();
            break;

        case NEXT_BUTTON:
            nextButtonPressHandler();
            break;

        case PREVIOUS_BUTTON:
            previousButtonPressHandler();
            break;

        case ONE_BUTTON:
            oneButtonPressHandler();
            break;

        default:
            break;
    }
}

void IRRemote::onTestButtonPress(std::function<void()> handler) {
    testButtonPressHandler = handler;
}

void IRRemote::onPlusButtonPress(std::function<void()> handler) {
    plusButtonPressHandler = handler;
}

void IRRemote::onMinusButtonPress(std::function<void()> handler) {
    minusButtonPressHandler = handler;
}

void IRRemote::onPlayButtonPress(std::function<void()> handler) {
    playButtonPressHandler = handler;
}

void IRRemote::onNextButtonPress(std::function<void()> handler) {
    nextButtonPressHandler = handler;
}

void IRRemote::onPreviousButtonPress(std::function<void()> handler) {
    previousButtonPressHandler = handler;
}

void IRRemote::onOneButtonPress(std::function<void()> handler) {
    oneButtonPressHandler = handler;
}