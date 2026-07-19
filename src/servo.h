#pragma once

void servoInit();

void servoSetLimits(float minAbsolutePosition, float maxAbsolutePosition);

// position is value between 0.0 and 1.0
void servoSetPosition(float position);

int servoGetCurrentAngle();

float servoGetCurrentPercent();