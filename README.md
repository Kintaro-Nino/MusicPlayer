# 界面布局简介

**菜单界面:**  
这里用到了QTabWidget来显示不同的界面，主要包含了：搜索音乐、播放音乐、播放历史这三个界面。并且菜单右上角含有搜索框，可实现在不同的QTabWidget界面都可进行音乐的搜索操作 

**搜索音乐界面:**  
搜索音乐界面主要由QListWidget和QLineEdit组成。QLineEdit用来实现音乐搜索框，QLineEdit最右侧添加了一个QAction控件（使用系统自带的QIcon:"edit-find"来标识），通过点击这个
QAction控件即可完成搜索音乐的操作。搜索音乐成功后，先会将搜索到的音乐信息保存到数据库中，再经由数据库显示到QListWidget中，点击QListWidget中的歌曲即可播放音乐并自动跳转到音乐播放界面。

**播放音乐界面:**  
播放音乐界面主要由QLisWidget和QLable、QSlider组成。QListWidget用于显示歌词，在搜索界面点击歌曲时，该歌曲的歌词信息会经由数据库显示到播放界面的QListWidget中。QLable主要
用于显示一些歌曲信息和控件的Icon。QSlider用来显示歌曲的播放进度和播放声音的大小，可以通过拖动QSlider来改变歌曲的播放进度或声音大小。

**历史播放界面:**  
历史播放界面由一个QListWidget构成，用来记录播放过的音乐信息（包含播放次数、上次播放时间等）。每次点击搜索界面歌曲列表中的歌曲，被点击的歌曲信息会保存到数据库中的history_lists表中，
每次程序运行时会先显示到QListWidget中，且不会因程序的多次运行、关闭导致记录丢失或记录出错。

# 功能说明

## 搜索界面功能说明

**音乐搜索部分信号与槽的连接:**
```
    connect(searchListWidget,&QListWidget::itemClicked,this,&Widget::musicClicked);
    connect(searchAction,&QAction::triggered,this,[=](){
        searchListWidget->clear();
        database->clearSearchMusicList();
        network->searchSongs(searchBar->text());
    });
```
搜索界面音乐列表点击时，触发musicClicked函数，完成点击音乐的播放功能。
搜索按钮QAction被点击时先清空音乐列表和数据库中的音乐搜索列表，之后获取到searchBar中的关键字进行搜索操作。

**musicClicked函数功能详解：**
```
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
```
点击搜索界面的音乐列表时触发。先获取被点击的searchListWidget音乐列表中对应音乐的行号，通过SQL语句根据行号进行查找获取数据库中的音乐信息。之后将得到的音乐信息进行进一步处理，emixsong_id用于获取音乐的详细信息（如歌词、播放url等），song_name和singer_name则被显示到音乐的播放界面。

**searchSongs函数功能详解：**
```
void NetWorkHandle::searchSongs(const QString &keyword,int page,int pageSize){
    QUrl url(searchApiUrl);
    QUrlQuery urlQuery;

    QString clienttime = QString::number(QDateTime::currentMSecsSinceEpoch());
    urlQuery.addQueryItem("callback", "callback123");
    urlQuery.addQueryItem("srcappid", "2919");
    urlQuery.addQueryItem("clientver", "1000");
    urlQuery.addQueryItem("clienttime", clienttime);
    urlQuery.addQueryItem("mid", "c7c5c52c6b0180bb590f86adfc6a3d9f");
    urlQuery.addQueryItem("uuid", "c7c5c52c6b0180bb590f86adfc6a3d9f");
    urlQuery.addQueryItem("dfid", "2UKyj52mWD344PHdeZ3HO92T");
    urlQuery.addQueryItem("keyword", keyword);
    urlQuery.addQueryItem("page", "1");
    urlQuery.addQueryItem("pagesize", "30");
    urlQuery.addQueryItem("bitrate", "0");
    urlQuery.addQueryItem("isfuzzy", "0");
    urlQuery.addQueryItem("inputtype", "0");
    urlQuery.addQueryItem("platform", "WebFilter");
    urlQuery.addQueryItem("userid", "2442654474");
    urlQuery.addQueryItem("iscorrection", "1");
    urlQuery.addQueryItem("privilege_filter", "0");
    urlQuery.addQueryItem("filter", "10");
    urlQuery.addQueryItem("token", "34d112728963a8e560d0c4beaa8052fdbbbd4242785a66a4a95ec37c9f416aa6");
    urlQuery.addQueryItem("appid", "1014");
    urlQuery.addQueryItem("signature", searchSignature(clienttime, keyword));

    url.setQuery(urlQuery);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36 Edg/143.0.0.0");
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("requestType","search");
}
```
将得到的关键字通过URL来搜索音乐。这里采用的是酷狗音乐的api

const QString searchApiUrl="https://complexsearch.kugou.com/v2/search/song?";

const QString downloadApiUrl="https://wwwapi.kugou.com/play/songinfo?";

通过添加一些必要的urlQuery来完成网络搜索。通过创建一个HTTP请求对象，再封装请求的 URL、头部信息，由QNetworkAccessManager对象发送get请求，将得到的响应存放至reply指针中
便于后续对reply响应信息的处理。这里设置reply响应的属性是用来区分"search"和"detail"的reply响应，防止onRequestFinished错误接收响应信息。

**生成API请求签名:**
```
QString NetWorkHandle::searchSignature(QString clienttime, QString keyword) {
    QStringList params;
    params << "NVPh5oo715z5DIWAeQlhMDsWXXQV4hwt";
    params << "appid=1014";
    params << "bitrate=0";
    params << "callback=callback123";
    params << QString("clienttime=%1").arg(clienttime);
    params << "clientver=1000";
    params << "dfid=2UKyj52mWD344PHdeZ3HO92T";
    params << "filter=10";
    params << "inputtype=0";
    params << "iscorrection=1";
    params << "isfuzzy=0";
    params << QString("keyword=%1").arg(keyword);
    params << "mid=c7c5c52c6b0180bb590f86adfc6a3d9f";
    params << "page=1";
    params << "pagesize=30";
    params << "platform=WebFilter";
    params << "privilege_filter=0";
    params << "srcappid=2919";
    params << "token=34d112728963a8e560d0c4beaa8052fdbbbd4242785a66a4a95ec37c9f416aa6";
    params << "userid=2442654474";
    params << "uuid=c7c5c52c6b0180bb590f86adfc6a3d9f";
    params << "NVPh5oo715z5DIWAeQlhMDsWXXQV4hwt";

    // 拼接所有参数
    QString concatenated = params.join("");

    // 计算MD5
    QByteArray hash = QCryptographicHash::hash(
        concatenated.toUtf8(),
        QCryptographicHash::Md5
        );

    // 转换为小写十六进制字符串
    QString signature = QString(hash.toHex()).toLower();
    return signature;
}

QString NetWorkHandle::detailSignature(QString clienttime, QString audioId){
    QStringList params;
    params << "NVPh5oo715z5DIWAeQlhMDsWXXQV4hwt";
    params << "appid=1014";
    params << QString("clienttime=%1").arg(clienttime);
    params << "clientver=20000";
    params << "dfid=2UKyj52mWD344PHdeZ3HO92T";
    params << QString("encode_album_audio_id=%1").arg(audioId);
    params << "mid=c7c5c52c6b0180bb590f86adfc6a3d9f";
    params << "platid=4";
    params << "srcappid=2919";
    params << "token=34d112728963a8e560d0c4beaa8052fdbbbd4242785a66a4a95ec37c9f416aa6";
    params << "userid=2442654474";
    params << "uuid=c7c5c52c6b0180bb590f86adfc6a3d9f";
    params << "NVPh5oo715z5DIWAeQlhMDsWXXQV4hwt";

    QString concatenated = params.join("");

    QByteArray hash = QCryptographicHash::hash(
        concatenated.toUtf8(),
        QCryptographicHash::Md5
        );

    QString signature = QString(hash.toHex()).toLower();
    return signature;
}
```
searchSignature函数是在调用搜索API时生成请求签名的函数，而detailSignature是在调用获取歌曲详情API时生成请求签名。
他们都使用相同的签名算法：参数拼接 → MD5哈希 → 小写十六进制，这里函数中的参数均为算法所需要的参数。

**onRequestFinished函数功能详解:**

当完成HTTP请求后会即触发QNetworkAccessManger::finished函数，通过信号与槽的连接即可实现及时处理reply响应，对应的信号连接如下:

```
connect(networkManager, &QNetworkAccessManager::finished,this,&NetWorkHandle::onRequestFinished);
```

```
void NetWorkHandle::onRequestFinished(QNetworkReply *reply) {
    if (!reply) return;

    if (reply->error() != QNetworkReply::NoError) {
        QMessageBox::critical(nullptr,"网络应答错误",reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();
    QString requestType = reply->property("requestType").toString();

    if (requestType == "search") {
        QList<QVariantMap> songs = parseSearch(data);
        emit searchFinished(songs);
    } else if (requestType == "detail") {
        QVariantMap songDetail = parseSongDetail(data);
        emit songDetailFinished(songDetail);
    }

    reply->deleteLater();
}
```
首先判断reply是否合法、是否出现错误，若不合法或出错即返回将不会对reply响应信息做任何处理。之后将合法且无错误的reply响应信息进行进一步处理，通过parseSearch函数和parseSongDetail函数
分别对不同类型的reply响应进行处理，将处理后得到的歌曲信息通过emit进行发射用于后续继续处理。

**parseSearch函数功能详解:**
```
QList<QVariantMap> NetWorkHandle::parseSearch(const QByteArray &data) {
    QList<QVariantMap> songs;

    // 1. 提取callback中的JSON
    QString responseText = QString::fromUtf8(data);

    QRegularExpression regex(R"(callback\d+\((.*)\))");
    QRegularExpressionMatch match = regex.match(responseText);

    if (!match.hasMatch()) {
        return songs;
    }

    QString jsonStr = match.captured(1);
    jsonStr = jsonStr.trimmed();

    if (jsonStr.endsWith(';') || jsonStr.endsWith(',')) {
        jsonStr.chop(1);
    }
    jsonStr = jsonStr.trimmed();

    // 2. 解析JSON
    QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
    if (doc.isNull() || !doc.isObject()) {
        return songs;
    }

    QJsonObject root = doc.object();

    // 3. 检查状态
    if (root["status"].toInt() != 1) {
        return songs;
    }

    // 4. 提取lists数组
    QJsonArray listsArray = root["data"].toObject()["lists"].toArray();

    // 5. 遍历并解析每首歌曲
    for (const QJsonValue &value : listsArray) {
        QJsonObject songObj = value.toObject();
        QVariantMap song;

        song["song_name"] = songObj["SongName"].toString();
        song["singer_name"] = songObj["SingerName"].toString();
        song["duration"] = songObj["Duration"].toInt();
        song["emixsong_id"] = songObj["EMixSongID"].toString();

        songs.append(song);
    }

    return songs;
}
```
通过对处理后的reply响应进一步处理转化为json格式进行解析，通过解析每一首歌曲的json信息得到每一首歌曲的song_name、singer_name、duration、emixsong_id信息存储到QVariantMap中
返回得到的歌曲信息用于后续处理。

**parseSongDetail函数功能详解:**
```
QVariantMap NetWorkHandle::parseSongDetail(const QByteArray &data){
    QVariantMap detail;

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return detail;
    }

    QJsonObject root = doc.object();
    if (!root.contains("data")) {
        return detail;
    }

    QJsonObject dataObj = root.value("data").toObject();

    detail["play_url"] = dataObj.value("play_url").toString();
    detail["lyrics"] = dataObj.value("lyrics").toString();
    detail["song_name"] = dataObj.value("song_name").toString();
    detail["singer_name"] = dataObj.value("author_name").toString();
    detail["hash"]=dataObj.value("hash").toString();

    return detail;
}
```
通过对处理后的reply响应进一步处理转化为json格式进行解析，得到每一首歌曲的play_url、lyrics、song_name、singer_name、hash信息存储到QVariantMap中
返回得到的歌曲详细信息用于后续处理。

## 播放界面功能说明

**音乐播放部分信号与槽的连接:**

```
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
```
点击播放界面“播放”按钮实现音乐的播放和暂停功能。当“播放”按钮点击时，先判断音乐是否正在播放，如果当前音乐正在播放则执行onPauseClicked函数实现暂停的功能并将播放图标切换为暂停图标；
当音乐没有在播放时，先判断播放器是否具有播放url，若没有播放url则此时点击无效（防止在没有点击音乐时点击“播放”按钮改变播放图标），若存在播放url则执行onPlayClicked函数实现音乐
的播放功能并将播放图标切换为正在播放图标。

```
connect(preSong,&QPushButton::clicked,this,[=](){
        if(searchListWidget->currentRow()>0){
            searchListWidget->setCurrentRow(searchListWidget->currentRow()-1);
            emit searchListWidget->itemClicked(searchListWidget->currentItem());
        }
    });

connect(nextSong,&QPushButton::clicked,this,[=](){
        if(searchListWidget->currentRow()<searchListWidget->count()-1){
            searchListWidget->setCurrentRow(searchListWidget->currentRow()+1);
            emit searchListWidget->itemClicked(searchListWidget->currentItem());
        }
    });
```
这两个信号与槽的连接是实现切换音乐的功能（上一曲、下一曲）。当播放界面的“上一曲”按钮点击时会先判断当前音乐所处音乐搜索界面中搜索列表中的位置（行号），若此时点击“上一曲”按钮
已经没有上一曲则此时点击无效，否则则根据搜索列表的行号进行切换音乐。下一曲实现功能与上一曲相同这里就不再赘述。

```
connect(voiceBar,&QSlider::valueChanged,music,&PlayMusic::onVoiceBarChanged);

connect(progressBar,&QSlider::valueChanged,music,&PlayMusic::onProgressBarChanged);

connect(voice,&QPushButton::clicked,this,&Widget::onVoiceClicked);
```
这三个信号与槽的连接是实现对播放声音大小的控制（滑动条）、播放进度的控制（滑动条）、声音的静音的打开与关闭。具体实现可以参考对应的槽函数，实现较为简单。

**音乐播放进度及总时间:**

首先连接QMediaPlayer的两个信号，检测当前音乐播放进度的变化和总时间。根据当前音乐播放进度的变化及总时间，经由槽函数进一步处理通过准确的时间显示到音乐的播放界面。
```
connect(music->player,&QMediaPlayer::positionChanged,this,&Widget::currentTimeChanged);
connect(music->player,&QMediaPlayer::durationChanged,this,&Widget::totalTimeChanged);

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
```
当前音乐的播放进度发生变化时，会触发currentTimeChanged函数QMediaPlayer中的positionChanged函数会传递一个参数给currentTimeChanged函数，此参数为当前音乐的播放进度信息（精确到毫秒）。
currentTimeChanged函数在接收到这个参数时就会对其进行处理，为了正确的显示到播放界面，这里设置了防误触滑动条、阻塞其他信号对其的影响，之后通过简单的计算以分钟+秒数的形式显示到音乐的
播放界面。totalTimeChanged函数则用来调整播放进度滑动条及显示音乐的总时长。

**歌词的显示:**

当歌曲详细信息解析完成后触发musicPlay函数，实现音乐的播放和歌词的显示。
```
connect(network,&NetWorkHandle::songDetailFinished,this,&Widget::musicPlay);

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
```
musicPlay函数通过接收songDetailFinished函数的参数获取当前歌曲的详细信息。先读歌曲详细信息中的播放url并设置播放源完成音乐的播放，之后清空歌词列表读取当前歌曲的详细歌词
以一句歌词一行的形式显示到歌词列表。

## 历史播放界面功能说明

**历史播放界面信号与槽的连接:**

```
    connect(network,&NetWorkHandle::songDetailFinished,database,&DatabaseHandle::insertHistoryMusicList);
    connect(network,&NetWorkHandle::songDetailFinished,this,&Widget::setHistoryMusicList);
```
通过连接songDetailFinished函数实现播放音乐即将其插入到播放历史表中并将其显示到播放历史列表。

**insertHistoryMusicList函数功能详解:**
```
bool DatabaseHandle::insertHistoryMusicList(const QVariantMap &songInfo){
    if(songExists(songInfo.value("hash").toString())){
        sqlQuery->prepare("UPDATE history_lists SET play_count=play_count+1,last_played=datetime('now','localtime') WHERE hash=:hash");

        sqlQuery->bindValue(":hash",songInfo.value("hash"));

        if(!sqlQuery->exec()){
            QMessageBox::critical(nullptr,"数据库更新错误",sqlQuery->lastError().text());
            return false;
        }
        return true;
    }
    else{
        sqlQuery->prepare("INSERT INTO history_lists (song_name, singer_name, hash) "
                      "VALUES (:song_name, :singer_name, :hash)");

        sqlQuery->bindValue(":song_name", songInfo.value("song_name"));
        sqlQuery->bindValue(":singer_name", songInfo.value("singer_name"));
        sqlQuery->bindValue(":hash", songInfo.value("hash"));

        if(!sqlQuery->exec()){
            QMessageBox::critical(nullptr,"数据库插入错误",sqlQuery->lastError().text());
            return false;
        }
        return true;
    }
}
```
insertHistoryMusicList函数通过接收到的歌曲详细信息，通过sql语句判断其是否已经存在于历史播放表中，若存在则将其播放次数加1，若不存在则将其存入历史播放表中。
这里还通过QMessageBox来显示sql语句是否执行出错，方便在调试过程中快速判断错误点。

**setHistoryMusicList函数详解:**
```
void Widget::setHistoryMusicList(){
    QList<QVariantMap> songList=database->getHistoryMusicList();
    if(songList.count()==0) return;
    historyListWidget->clear();
    for(int i=0;i<songList.size();i++){
        QListWidgetItem *item=new QListWidgetItem(songList[i].value("song_name").toString()+"  "+songList[i].value("singer_name").toString()+"  播放次数:"+songList[i].value("play_count").toString()+"  上次播放时间:"+songList[i].value("last_played").toString());
        historyListWidget->addItem(item);
    }
}
```
setHistoryMusicList函数在完成音乐的播放后就会将新添加的音乐显示到历史播放列表中或更新历史播放列表中音乐的播放次数。首先获取数据库中的历史播放表，若历史播放表为空则返回（即什么也不执行），
若历史播放表中不为空则清空历史播放界面中的历史播放列表，之后将历史播放表中的信息显示到历史播放列表中实现历史播放列表的实时更新。通过先建立数据库表保存到历史表中可以实现下次启动时任然保留
上次音乐的播放记录，使历史播放的记录更加准确。
