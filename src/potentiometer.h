#pragma once

enum Potentiometer
{
    POT_MIN,
    POT_MAX,
    POT_POSITION
};

void potentiometerInit();

int potentiometerReadRaw(Potentiometer pot);

float potentiometerReadPercent(Potentiometer pot);