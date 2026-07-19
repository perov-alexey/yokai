#pragma once

void servoInit();

void servoSetLimits(int minPosition, int maxPosition);

void servoSetPosition(float position);

int servoGetCurrentAngle();

float servoGetCurrentPercent();