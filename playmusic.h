#ifndef PLAYMUSIC_H
#define PLAYMUSIC_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include <QMediaMetaData>
class PlayMusic : public QObject
{
    Q_OBJECT
public:
    explicit PlayMusic(QObject *parent = nullptr);
    ~PlayMusic();

    QMediaPlayer *player;
    QAudioOutput *audioOutput;

public slots:
    void onPlayClicked();
    void onPauseClicked();
    void onVoiceBarChanged(int value);
    void onProgressBarChanged(int value);
};

#endif // PLAYMUSIC_H
