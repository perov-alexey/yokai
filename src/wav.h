#pragma once

#include <Arduino.h>

struct WavHeader
{
    char riff[4];
    uint32_t fileSize;
    char wave[4];

    char fmt[4];
    uint32_t fmtSize;

    uint16_t audioFormat;
    uint16_t channels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
};

struct WavChunk
{
    char id[4];
    uint32_t size;
};

bool wavPlay(const uint8_t* wavData, size_t wavSize);