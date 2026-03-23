#include "playmusic.h"

PlayMusic::PlayMusic(QObject *parent)
    : QObject{parent}
{
    player=new QMediaPlayer(this);
    audioOutput=new QAudioOutput;
    player->setAudioOutput(audioOutput);
}

PlayMusic::~PlayMusic()
{
    delete player;
    delete audioOutput;
}

void PlayMusic::onPlayClicked(){
    player->play();
}

void PlayMusic::onPauseClicked(){
    player->pause();
}

void PlayMusic::onVoiceBarChanged(int value){
    audioOutput->setVolume(value/100.0f);
}

void PlayMusic::onProgressBarChanged(int value){
    player->setPosition(value);
}
