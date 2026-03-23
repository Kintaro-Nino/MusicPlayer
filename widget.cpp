#include "widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    this->resize(1000,600);
    music=new PlayMusic(this);
    network=new NetWorkHandle(this);
    database=new DatabaseHandle(this);
    database->initDatabase();
    database->createTables();

    connect(music->player,&QMediaPlayer::positionChanged,this,&Widget::currentTimeChanged);
    connect(music->player,&QMediaPlayer::durationChanged,this,&Widget::totalTimeChanged);
    connect(music->player,&QMediaPlayer::mediaStatusChanged,this,[=](){
        if(QMediaPlayer::EndOfMedia==music->player->mediaStatus()){
            progressBar->setValue(0);
            play->setIcon(QIcon(":/Image/pause.png"));
        }
    });
    connect(network,&NetWorkHandle::searchFinished,database,&DatabaseHandle::insertSearchMusicList);
    connect(network,&NetWorkHandle::searchFinished,this,&Widget::setSearchMusicList);
    connect(network,&NetWorkHandle::songDetailFinished,this,&Widget::musicPlay);
    connect(network,&NetWorkHandle::songDetailFinished,database,&DatabaseHandle::insertHistoryMusicList);
    connect(network,&NetWorkHandle::songDetailFinished,this,&Widget::setHistoryMusicList);
    pageInit();
}

Widget::~Widget() {}

void Widget::pageInit(){
    //菜单页面
    tabWidget=new QTabWidget;
    mainLayout=new QVBoxLayout(this);

    musicImageLabel=new QLabel("Music");
    mainSearchWidget=new QWidget;
    mainSearchWidgetLayout=new QHBoxLayout(mainSearchWidget);
    mainSearchBar=new QLineEdit;
    mainSearchAction=new QAction;
    connect(mainSearchAction,&QAction::triggered,this,[=](){
        searchListWidget->clear();
        database->clearSearchMusicList();
        network->searchSongs(mainSearchBar->text());
        tabWidget->setCurrentWidget(searchMusicPage);
    });

    moodLabel=new QLabel("搜索");
    mainSearchWidgetLayout->addWidget(mainSearchBar);
    mainSearchWidgetLayout->addWidget(moodLabel);
    mainSearchWidgetLayout->setContentsMargins(0,0,10,10);

    mainSearchAction->setIcon(QIcon::fromTheme("edit-find"));
    mainSearchBar->addAction(mainSearchAction,QLineEdit::TrailingPosition);
    tabWidget->setCornerWidget(musicImageLabel,Qt::TopLeftCorner);
    tabWidget->setCornerWidget(mainSearchWidget,Qt::TopRightCorner);
    musicImageLabel->setStyleSheet("QLabel{min-width:100px;min-height:40px;text-align:center}");
    mainSearchBar->setStyleSheet("QLineEdit{width:200px;height:40px}");
    tabWidget->setStyleSheet("QTabBar::tab{width:80px;height:40px;border:0px}"
                             "QTabBar::tab:selected{background-color:cyan;color:white}"
                             "QTabBar::tab:hover:!selected{color:cyan}");
    //音乐搜索页面
    searchMusicPageLayout=new QGridLayout;
    searchMusicPage=new QWidget;
    searchListWidget=new QListWidget;
    searchBar=new QLineEdit;
    searchAction=new QAction;

    connect(searchListWidget,&QListWidget::itemClicked,this,&Widget::musicClicked);
    connect(searchAction,&QAction::triggered,this,[=](){
        searchListWidget->clear();
        database->clearSearchMusicList();
        network->searchSongs(searchBar->text());
    });

    searchAction->setIcon(QIcon::fromTheme("edit-find"));
    searchBar->addAction(searchAction,QLineEdit::TrailingPosition);
    searchBar->setStyleSheet("QLineEdit{height:40px;margin:50px 0px 50px 0px;padding:0px 10px 0px 10px}");    // 上 右 下 左

    searchMusicPageLayout->setColumnStretch(0,1);
    searchMusicPageLayout->setColumnStretch(1,4);
    searchMusicPageLayout->setColumnStretch(2,1);

    searchMusicPageLayout->addWidget(searchBar,1,1,1,1);
    searchMusicPageLayout->addWidget(searchListWidget,2,0,1,3);

    searchMusicPage->setLayout(searchMusicPageLayout);

    //音乐播放页面
    playMusicPage=new QWidget;
    playListWidget=new QListWidget;
    play=new QPushButton;
    play->setIcon(QIcon(":/Image/pause.png"));
    play->setStyleSheet("QPushButton{width:50px;height:50px;border:none;qproperty-iconSize:50px;}");
    connect(play,&QPushButton::clicked,this,[=](){
        if(!music->player->isPlaying()){
            if(!music->player->source().isEmpty()){
                music->onPlayClicked();
                play->setIcon(QIcon(":/Image/play.png"));
            }
        }
        else{
            music->onPauseClicked();
            play->setIcon(QIcon(":/Image/pause.png"));
        }
    });

    preSong=new QPushButton;
    preSong->setIcon(QIcon(":/Image/presong.png"));
    preSong->setStyleSheet("QPushButton{width:40px;height:40px;border:none;qproperty-iconSize:40px;}");
    connect(preSong,&QPushButton::clicked,this,[=](){
        if(searchListWidget->currentRow()>0){
            searchListWidget->setCurrentRow(searchListWidget->currentRow()-1);
            emit searchListWidget->itemClicked(searchListWidget->currentItem());
        }
    });

    nextSong=new QPushButton;
    nextSong->setIcon(QIcon(":/Image/nextsong.png"));
    nextSong->setStyleSheet("QPushButton{width:40px;height:40px;border:none;qproperty-iconSize:40px;}");
    connect(nextSong,&QPushButton::clicked,this,[=](){
        if(searchListWidget->currentRow()<searchListWidget->count()-1){
            searchListWidget->setCurrentRow(searchListWidget->currentRow()+1);
            emit searchListWidget->itemClicked(searchListWidget->currentItem());
        }
    });

    voiceBar=new QSlider(Qt::Horizontal);
    voiceBar->setRange(0,100);
    connect(voiceBar,&QSlider::valueChanged,music,&PlayMusic::onVoiceBarChanged);
    voiceBar->setValue(30);

    progressBar=new QSlider(Qt::Horizontal);
    connect(progressBar,&QSlider::valueChanged,music,&PlayMusic::onProgressBarChanged);

    songName=new QLabel("songname");
    songTime=new QLabel("0:0/0:0");
    voice=new QPushButton;
    voice->setIcon(QIcon(":/Image/voice.png"));
    voice->setStyleSheet("QPushButton{width:20px;height:20px;border:none;qproperty-iconSize:20px;}");
    connect(voice,&QPushButton::clicked,this,&Widget::onVoiceClicked);

    playMusicPageLayout=new QGridLayout(playMusicPage);
    childLayout1=new QHBoxLayout;
    childLayout2=new QHBoxLayout;
    childLayout3=new QHBoxLayout;

    playMusicPageLayout->addWidget(playListWidget,0,0,1,6);
    playMusicPageLayout->addWidget(progressBar,1,0,1,6);
    childLayout1->addWidget(songName);
    childLayout1->addWidget(songTime);
    childLayout2->addWidget(preSong);
    childLayout2->addWidget(play);
    childLayout2->addWidget(nextSong);
    childLayout2->setContentsMargins(250,0,250,0);
    childLayout3->addWidget(voice);
    childLayout3->addWidget(voiceBar);
    playMusicPageLayout->addLayout(childLayout1,2,0,1,2);
    playMusicPageLayout->addLayout(childLayout2,2,2,1,2);
    playMusicPageLayout->addLayout(childLayout3,2,4,1,2);


    //历史播放页面
    playMusicHistoryPage=new QWidget;
    historyListWidget=new QListWidget;
    historyImage=new QLabel;
    playMusicHistoryPageLayout=new QVBoxLayout(playMusicHistoryPage);

    playMusicHistoryPageLayout->addWidget(historyImage);
    playMusicHistoryPageLayout->addWidget(historyListWidget);

    setHistoryMusicList();

    //添加页面到窗口
    tabWidget->addTab(searchMusicPage,"搜索音乐");
    tabWidget->addTab(playMusicPage,"播放音乐");
    tabWidget->addTab(playMusicHistoryPage,"播放历史");

    mainLayout->addWidget(tabWidget);
}

void Widget::setSearchMusicList(){
    QList<QVariantMap> songList=database->getSearchMusicList();
    for(int i=0;i<songList.count();i++){
        QListWidgetItem *item=new QListWidgetItem(songList[i].value("song_name").toString()+"  "+songList[i].value("singer_name").toString());
        searchListWidget->addItem(item);
    }
}

void Widget::musicClicked(QListWidgetItem *item){
    int number=searchListWidget->row(item);
    database->sqlQuery->prepare("SELECT emixsong_id,song_name,singer_name FROM search_lists WHERE id=:id");
    database->sqlQuery->bindValue(":id",number);

    if(!database->sqlQuery->exec()){
        QMessageBox::critical(this,"查询搜索歌曲表失败",database->sqlQuery->lastError().text());
        return;
    }

    database->sqlQuery->next();
    QString emixsongId=database->sqlQuery->value(0).toString();
    songName->setText(database->sqlQuery->value(1).toString()+"-"+database->sqlQuery->value(2).toString());
    network->getSongDetail(emixsongId);
}

void Widget::musicPlay(const QVariantMap &songDetail){
    music->player->setSource(QUrl::fromUserInput(songDetail["play_url"].toString()));
    music->onPlayClicked();
    play->setIcon(QIcon(":/Image/play.png"));
    playListWidget->clear();
    QStringList lyrics=songDetail["lyrics"].toString().split("\r\n");
    for(int i=0;i<lyrics.size();i++){
        if(lyrics[0].contains("[00:00.")){
            lyrics.removeLast();
            break;
        }
        lyrics.removeFirst();
    }
    for(auto lyric:lyrics){
        QListWidgetItem *item=new QListWidgetItem(lyric);
        item->setTextAlignment(Qt::AlignCenter);
        playListWidget->addItem(item);
    }
}

void Widget::setHistoryMusicList(){
    QList<QVariantMap> songList=database->getHistoryMusicList();
    if(songList.count()==0) return;
    historyListWidget->clear();
    for(int i=0;i<songList.size();i++){
        QListWidgetItem *item=new QListWidgetItem(songList[i].value("song_name").toString()+"  "+songList[i].value("singer_name").toString()+"  播放次数:"+songList[i].value("play_count").toString()+"  上次播放时间:"+songList[i].value("last_played").toString());
        historyListWidget->addItem(item);
    }
}

void Widget::currentTimeChanged(qint64 currentTime){
    if(progressBar->isSliderDown()) return;
    progressBar->blockSignals(true);
    progressBar->setSliderPosition(currentTime);
    progressBar->blockSignals(false);
    int sec=currentTime/1000;
    int min=sec/60;
    sec=sec%60;
    songCurrentTime=QString("%1:%2").arg(min).arg(sec);
    songTime->setText(songCurrentTime+"/"+songTotalTime);
}

void Widget::totalTimeChanged(qint64 totalTime){
    progressBar->setMaximum(totalTime);
    progressBar->setSliderPosition(0);
    int sec=totalTime/1000;
    int min=sec/60;
    sec=sec%60;
    songTotalTime=QString("%1:%2").arg(min).arg(sec);
    songCurrentTime="0:0";
    songTime->setText(songCurrentTime+"/"+songTotalTime);
}

void Widget::onVoiceClicked(){
    bool mute=music->audioOutput->isMuted();
    if(mute){
        voice->setIcon(QIcon(":/Image/voice.png"));
    }
    else{
        voice->setIcon(QIcon(":/Image/mute.png"));
    }
    music->audioOutput->setMuted(!mute);
}
