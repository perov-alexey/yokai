#pragma once

#include "animation.h"
#include "audio.h"
#include "irremote.h"

class Yokai {
    public:
        Yokai(Animation& animation, Audio& audio, IRRemote& irRemote);

        void init();
        void scare();
        void test();

    private:
        Animation& animation;
        Audio& audio;
        IRRemote& irRemote;
};