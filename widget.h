#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QTabWidget>
#include <QBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QSlider>
#include <QGroupBox>
#include <QVariantMap>
#include <QIcon>
#include "databasehandle.h"
#include "networkhandle.h"
#include "playmusic.h"

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    PlayMusic *music;
    NetWorkHandle *network;
    DatabaseHandle *database;
    //菜单控件
    QTabWidget *tabWidget;
    QVBoxLayout *mainLayout;
    QLabel *musicImageLabel;
    QWidget *mainSearchWidget;
    QHBoxLayout *mainSearchWidgetLayout;
    QLineEdit *mainSearchBar;
    QAction *mainSearchAction;
    QLabel *moodLabel;

    //音乐搜索页面控件
    QGridLayout *searchMusicPageLayout;
    QWidget *searchMusicPage;
    QListWidget *searchListWidget;
    QLineEdit *searchBar;
    QAction *searchAction;

    //音乐播放页面控件
    QWidget *playMusicPage;
    QListWidget *playListWidget;
    QPushButton *play;
    QPushButton *preSong;
    QPushButton *nextSong;
    QSlider *voiceBar;
    QSlider *progressBar;
    QLabel *songName;
    QLabel *songTime;
    QString songCurrentTime;
    QString songTotalTime;
    QPushButton *voice;
    QGridLayout *playMusicPageLayout;
    QHBoxLayout *childLayout1;
    QHBoxLayout *childLayout2;
    QHBoxLayout *childLayout3;


    //历史播放页面控件
    QWidget *playMusicHistoryPage;
    QListWidget *historyListWidget;
    QLabel *historyImage;
    QVBoxLayout *playMusicHistoryPageLayout;

    void pageInit();

private slots:
    void setSearchMusicList();
    void setHistoryMusicList();
    void musicClicked(QListWidgetItem *item);
    void musicPlay(const QVariantMap &songDetail);
    void currentTimeChanged(qint64 currentTime);
    void totalTimeChanged(qint64 totalTime);
    void onVoiceClicked();
};
#endif // WIDGET_H
