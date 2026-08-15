#include "yokai.h"
#include "animation.h"
#include "audio.h"
#include "irremote.h"

void yokaiScare() {
    animationPlayWave();
    audioPlay("/test.wav");
}

void yokaiInit() {
    irremoteOnPlayButtonPress(yokaiScare);
}

