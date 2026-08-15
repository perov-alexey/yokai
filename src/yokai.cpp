#include "yokai.h"
#include "animation.h"
#include "audio.h"
#include "pcm1644m.h"
#include "irremote.h"

void yokaiScare() {
    animationPlayWave();
    audioPlay();
}

void yokaiInit() {
    irremoteOnPlayButtonPress(yokaiScare);
}

