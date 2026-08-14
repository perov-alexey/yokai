#pragma once

enum DebugMode
{
    DEBUG_OFF,
    DEBUG_MIN,
    DEBUG_MAX,
    DEBUG_POSITION
};

void debugInit();

DebugMode debugGetCurrentMode();