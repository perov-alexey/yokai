#include <Arduino.h>
#include "irremote.h"
#include "config.h"
#include <IRrecv.h>

IRrecv irrecv(IRREMOTE_PIN);
decode_results results;

static uint64_t s_lastButton;

constexpr uint64_t ON_BUTTON = 0x00FFA25DULL;
constexpr uint64_t TEST_BUTTON = 0x00FF22DDULL;
constexpr uint64_t PLUS_BUTTON = 0x00FF02FDULL;
constexpr uint64_t MINUS_BUTTON = 0x00FF9867ULL;
constexpr uint64_t PLAY_BUTTON = 0x00FFA857ULL;
constexpr uint64_t NEXT_BUTTON = 0x00FF906FULL;
constexpr uint64_t PREVIOUS_BUTTON = 0x00FFE01FULL;

constexpr uint64_t BUTTON_HOLD = 0xFFFFFFFFFFFFFFFFULL;

static std::function<void()> s_testButtonPressHandler;
static std::function<void()> s_plusButtonPressHandler;
static std::function<void()> s_minusButtonPressHandler;
static std::function<void()> s_playButtonPressHandler;
static std::function<void()> s_nextButtonPressHandler;
static std::function<void()> s_previousButtonPressHandler;

void irremoteInit() {
    irrecv.enableIRIn();
}

static void processSignal(uint64_t signal) {
    if (signal == BUTTON_HOLD) {
        signal = s_lastButton;
    }
    
    switch (signal) {
        case TEST_BUTTON:
            s_testButtonPressHandler();
            break;
        
        case PLUS_BUTTON:
            s_plusButtonPressHandler();
            break;
        
        case MINUS_BUTTON:
            s_minusButtonPressHandler();
            break;

        case PLAY_BUTTON:
            s_playButtonPressHandler();
            break;

        case NEXT_BUTTON:
            s_nextButtonPressHandler();
            break;

        case PREVIOUS_BUTTON:
            s_previousButtonPressHandler();
            break;

        default:
            break;
    }
}

void irremoteUpdate() {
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

void irremoteOnTestButtonPress(std::function<void()> handler) {
    s_testButtonPressHandler = handler;
}

void irremoteOnPlusButtonPress(std::function<void()> handler) {
    s_plusButtonPressHandler = handler;
}

void irremoteOnMinusButtonPress(std::function<void()> handler) {
    s_minusButtonPressHandler = handler;
}

void irremoteOnPlayButtonPress(std::function<void()> handler) {
    s_playButtonPressHandler = handler;
}

void irremoteOnNextButtonPress(std::function<void()> handler) {
    s_nextButtonPressHandler = handler;
}

void irremoteOnPreviousButtonPress(std::function<void()> handler) {
    s_previousButtonPressHandler = handler;
}
