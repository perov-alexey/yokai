#pragma once

#include <functional>

void irremoteInit();

void irremoteUpdate();

void irremoteOnTestButtonPress(std::function<void()> handler);
void irremoteOnPlusButtonPress(std::function<void()> handler);
void irremoteOnMinusButtonPress(std::function<void()> handler);
void irremoteOnPlayButtonPress(std::function<void()> handler);
void irremoteOnNextButtonPress(std::function<void()> handler);
void irremoteOnPreviousButtonPress(std::function<void()> handler);