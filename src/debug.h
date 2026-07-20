#pragma once

enum Mode
{
    MODE_NORMAL,
    MODE_DEBUG,
};

void debugInit();

void debugUpdate();

void debugSwitchUpdate();

Mode getCurrentMode();