#include "yokai.h"
#include "animation.h"
#include "wav.h"
#include "pcm1644m.h"
#include "irremote.h"

void yokaiScare() {
    animationPlayWave();
    wavPlay(pcm1644m_wav, pcm1644m_wav_len);
}

void yokaiInit() {
    irremoteOnPlayButtonPress(yokaiScare);
}

