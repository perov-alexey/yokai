#include "yokai.h"

Yokai::Yokai(Animation& animation, Audio& audio, IRRemote& irRemote) : animation(animation), audio(audio), irRemote(irRemote) {
}

void Yokai::init() {
    irRemote.onPlayButtonPress([this]() {
        this->scare();
    });
}

void Yokai::scare() {
    animation.playWave();
    audio.play("/test.wav");
}