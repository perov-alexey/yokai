#pragma once

#include <functional>
#include <IRrecv.h>
#include "config.h"

class IRRemote {
    public:
        IRRemote(int irRemotePin);
        
        void init();
        void update();

        void onTestButtonPress(std::function<void()> handler);
        void onPlusButtonPress(std::function<void()> handler);
        void onMinusButtonPress(std::function<void()> handler);
        void onPlayButtonPress(std::function<void()> handler);
        void onNextButtonPress(std::function<void()> handler);
        void onPreviousButtonPress(std::function<void()> handler);
        void onOneButtonPress(std::function<void()> handler);

    private:
        std::function<void()> testButtonPressHandler;
        std::function<void()> plusButtonPressHandler;
        std::function<void()> minusButtonPressHandler;
        std::function<void()> playButtonPressHandler;
        std::function<void()> nextButtonPressHandler;
        std::function<void()> previousButtonPressHandler;
        std::function<void()> oneButtonPressHandler;

        void processSignal(uint64_t signal);

        IRrecv irrecv;
        decode_results results;
};