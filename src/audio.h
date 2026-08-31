#pragma once

#include "irremote.h"

#include "AudioFileSourceFS.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2S.h"
#include <SD_MMC.h>
#include <Preferences.h>

class Audio {
    public:
        Audio(int bckPin, int wsPin, int dataPin, IRRemote& irRemote);
    
        void init();
        void play(const char *filename);
        void update();

    private:
        Preferences preferences;
    
        static constexpr float VOLUME_STEP = 0.1;
    
        AudioGeneratorWAV *wav;
        AudioOutputI2S *out;

        const int bckPin; 
        const int wsPin;
        const int dataPin;

        IRRemote& irRemote;
        float volume = 0.1;

        void changeVolume(float newValue);
        void increaseVolume();
        void decreaseVolume();
};