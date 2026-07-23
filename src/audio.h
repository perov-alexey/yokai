#pragma once

void audioInit();

void audioPlayTone(int frequency);

void audioPlayPCM(const int16_t* samples, size_t sampleCount);

void audioUpdate();