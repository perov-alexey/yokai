#pragma once

struct Keyframe {
    float position;
    long durationMs;
};

const Keyframe waveAnimation[] = {
    {0.0f, 300},
    {1.0f, 300},
    {0.1f, 300},
    {0.9f, 300},
    {0.2f, 300},
    {0.8f, 300},
    {0.3f, 300},
    {0.7f, 300},
    {0.4f, 300},
    {0.6f, 300},
    {0.5f, 300},
};

void animationInit();

void animationPlayWave();

void animationUpdate();