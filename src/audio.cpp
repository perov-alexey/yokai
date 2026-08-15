#include <Arduino.h>
#include "audio.h"
#include "config.h"

#include "AudioFileSourceFS.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"

#include <SD_MMC.h>

static bool s_isPlaying = false;

AudioGeneratorWAV *wav;
AudioOutputI2S *out;

void audioInit() {
    SD_MMC.setPins(SD_CLK, SD_CMD, SD_D0);
    SD_MMC.begin("/sdcard", true);

    out = new AudioOutputI2S();
    out->SetPinout(AUDIO_BCK_PIN, AUDIO_WS_PIN, AUDIO_DATA_PIN);
    out->SetGain(0.1);
    out->SetOutputModeMono(true);

    wav = new AudioGeneratorWAV();
}

void audioPlay(const char *filename) {
    AudioFileSourceFS *file = new AudioFileSourceFS(SD_MMC, filename);
    wav->begin(file, out);
}

void audioUpdate() {
    if (wav->isRunning()) {
        if (!wav->loop()) {
            wav->stop();
        }
    }
}