#include <Arduino.h>
#include "audio.h"
#include "config.h"
#include "utils.h"

Audio::Audio(int bckPin, int wsPin, int dataPin, IRRemote& irRemote): bckPin(bckPin), wsPin(wsPin), dataPin(dataPin), irRemote(irRemote) {

}

void Audio::init() {
    SD_MMC.setPins(SD_CLK, SD_CMD, SD_D0);
    SD_MMC.begin("/sdcard", true);

    out = new AudioOutputI2S();
    out->SetPinout(bckPin, wsPin, dataPin);
    out->SetOutputModeMono(true);

    wav = new AudioGeneratorWAV();

    irRemote.onPlusButtonPress([this]() {
        this->increaseVolume();
    });
    irRemote.onMinusButtonPress([this]() {
        this->decreaseVolume();
    });

    preferences.begin("audio", true);
    float initialVolume = preferences.getFloat("volume", 0.1);
    preferences.end();

    changeVolume(initialVolume);
}

void Audio::play(const char *filename) {
    AudioFileSourceFS *file = new AudioFileSourceFS(SD_MMC, filename);
    wav->begin(file, out);
}

void Audio::update() {
    if (wav->isRunning()) {
        if (!wav->loop()) {
            wav->stop();
        }
    }
}

void Audio::changeVolume(float newValue) {
    Serial.printf("[Audio] Command to change volume received, requested value is %f\n", newValue);
    volume = clampf(newValue, 0.0, 1.0);
    out->SetGain(volume);

    preferences.begin("audio", false);
    preferences.putFloat("volume", volume);
    preferences.end();

    Serial.printf("[Audio] Volume set, new value is %f\n", volume);
}

void Audio::increaseVolume() {
    changeVolume(volume + VOLUME_STEP);
}

void Audio::decreaseVolume() {
    changeVolume(volume - VOLUME_STEP);
}