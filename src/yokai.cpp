#include "yokai.h"

Yokai::Yokai(Animation& animation, Audio& audio, IRRemote& irRemote) : animation(animation), audio(audio), irRemote(irRemote) {
}

void Yokai::init() {
    irRemote.onPlayButtonPress([this]() {
        this->scare();
    });
    irRemote.onOneButtonPress([this]() {
        this->test();
    });
}

void Yokai::scare() {
    animation.playWave();
    audio.play("/test.wav");
}

void Yokai::test() {
    animation.playTest();
}