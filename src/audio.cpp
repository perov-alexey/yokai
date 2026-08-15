#include <Arduino.h>
#include "audio.h"
#include "pcm1644m.h"
#include "config.h"

#include "AudioFileSourcePROGMEM.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"

static bool s_isPlaying = false;

AudioGeneratorWAV *wav;
AudioOutputI2S *out;

void audioInit() {
    out = new AudioOutputI2S();
    out->SetPinout(AUDIO_BCK_PIN, AUDIO_WS_PIN, AUDIO_DATA_PIN);
    out->SetGain(0.1);
    out->SetOutputModeMono(true);

    wav = new AudioGeneratorWAV();
}

void audioPlay() {
    AudioFileSourcePROGMEM *file = new AudioFileSourcePROGMEM(pcm1644m_wav, pcm1644m_wav_len);
    wav->begin(file, out);
}

void audioUpdate() {
    if (wav->isRunning()) {
        if (!wav->loop()) {
            wav->stop();
        }
    }
}