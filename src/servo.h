#pragma once

void servoInit();

// All values are between 0.0 and 1.0
void servoSetMinLimit(float minAbsolutePosition);
void servoSetMaxLimit(float maxAbsolutePosition);
void servoSetPosition(float position);

float servoGetMinLimit();
float servoGetMaxLimit();
float servoGetPosition();