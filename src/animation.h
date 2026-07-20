#pragma once

struct Keyframe {
    float position;
    long durationMs;
};

const Keyframe waveAnimation[] = {
    {1.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
    {1.0f, 200},
    {0.0f, 200},
};

void animationInit();

void animationPlayWave();

void animationUpdate();