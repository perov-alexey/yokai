#include <Arduino.h>
#include "audio.h"
#include "config.h"
#include "irremote.h"
#include "utils.h"

#include "AudioFileSourceFS.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"

#include <SD_MMC.h>

constexpr float VOLUME_STEP = 0.1;
static float s_volume = 0.1;

static AudioGeneratorWAV *wav;
static AudioOutputI2S *out;

static void changeVolume(float newValue) {
    Serial.printf("[Audio] Command to change volume received, requested value is %f\n", newValue);
    s_volume = clampf(newValue, 0.0, 1.0);
    out->SetGain(s_volume);
    Serial.printf("[Audio] Volume set, new value is %f\n", s_volume);
}

static void increaseVolume() {
    changeVolume(s_volume + VOLUME_STEP);
}

static void decreaseVolume() {
    changeVolume(s_volume - VOLUME_STEP);
}

void audioInit() {
    SD_MMC.setPins(SD_CLK, SD_CMD, SD_D0);
    SD_MMC.begin("/sdcard", true);

    out = new AudioOutputI2S();
    out->SetPinout(AUDIO_BCK_PIN, AUDIO_WS_PIN, AUDIO_DATA_PIN);
    out->SetGain(0.1);
    out->SetOutputModeMono(true);

    wav = new AudioGeneratorWAV();

    irremoteOnPlusButtonPress(increaseVolume);
    irremoteOnMinusButtonPress(decreaseVolume);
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