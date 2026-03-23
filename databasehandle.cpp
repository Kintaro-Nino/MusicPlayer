#include "databasehandle.h"

DatabaseHandle::DatabaseHandle(QObject *parent)
    : QObject{parent}
{
    songsDatabase=QSqlDatabase::addDatabase("QSQLITE");
    songsDatabase.setDatabaseName("songs.db");
    sqlQuery=new QSqlQuery;
}

DatabaseHandle::~DatabaseHandle(){
    if(songsDatabase.isOpen()) songsDatabase.close();
    delete sqlQuery;
}

bool DatabaseHandle::initDatabase(){
    if(!songsDatabase.open()){
        QMessageBox::critical(nullptr,"数据库初始化失败",sqlQuery->lastError().text());
        return false;
    }
    return true;
}


bool DatabaseHandle::clearSearchMusicList(){
    if(!sqlQuery->exec("DELETE FROM search_lists")){
        QMessageBox::critical(nullptr,"搜索表删除失败",sqlQuery->lastError().text());
        return false;
    }
    return true;
}

bool DatabaseHandle::insertSearchMusicList(const QList<QVariantMap> &songInfo){
    int id=0;
    for(int i=0;i<songInfo.count();i++){
        sqlQuery->prepare("INSERT INTO search_lists (id, song_name, singer_name, emixsong_id, duration) "
                                "VALUES (:id, :song_name, :singer_name, :emixsong_id, :duration)");

        sqlQuery->bindValue(":id",id++);
        sqlQuery->bindValue(":song_name", songInfo[i].value("song_name"));
        sqlQuery->bindValue(":singer_name",songInfo[i].value("singer_name"));
        sqlQuery->bindValue(":emixsong_id",songInfo[i].value("emixsong_id"));
        sqlQuery->bindValue(":duration",songInfo[i].value("duration"));

        if(!sqlQuery->exec()){
            QMessageBox::critical(nullptr,"数据库插入错误",sqlQuery->lastError().text());
            return false;
        }
    }
    return true;
}

QList<QVariantMap> DatabaseHandle::getSearchMusicList(){
    QList<QVariantMap> songInfo;

    sqlQuery->exec("SELECT *FROM search_lists ORDER BY timestamp DESC");

    while(sqlQuery->next()){
        QVariantMap record;
        QSqlRecord sqlRecord=sqlQuery->record();
        for(int i=0;i<sqlRecord.count();i++){
            record[sqlRecord.fieldName(i)]=sqlQuery->value(i);
        }
        songInfo.append(record);
    }

    return songInfo;
}

bool DatabaseHandle::clearHistoryMusicList(){
    if(!sqlQuery->exec("DELETE FROM history_lists")){
        QMessageBox::critical(nullptr,"历史表删除失败",sqlQuery->lastError().text());
        return false;
    }
    return true;
}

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

QList<QVariantMap> DatabaseHandle::getHistoryMusicList(){
    QList<QVariantMap> songInfo;

    sqlQuery->exec("SELECT *FROM history_lists ORDER BY last_played DESC");

    while(sqlQuery->next()){
        QVariantMap record;
        QSqlRecord sqlRecord=sqlQuery->record();
        for(int i=0;i<sqlRecord.count();i++){
            record[sqlRecord.fieldName(i)]=sqlQuery->value(i);
        }
        songInfo.append(record);
    }

    return songInfo;
}

bool DatabaseHandle::songExists(const QString &hash){
    sqlQuery->prepare("SELECT COUNT(*) FROM history_lists WHERE hash=:hash");
    sqlQuery->bindValue(":hash",hash);

    if(sqlQuery->exec()&&sqlQuery->next()){
        return sqlQuery->value(0).toInt()>0;
    }

    return false;
}

bool DatabaseHandle::createTables(){
    QString sql="CREATE TABLE IF NOT EXISTS search_lists("
                  "id INTEGER PRIMARY KEY,"
                  "song_name TEXT,"
                  "singer_name TEXT,"
                  "emixsong_id TEXT,"
                  "duration INTEGER,"
                  "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP)";

    if(!sqlQuery->exec(sql)){
        QMessageBox::critical(nullptr,"创建搜索歌曲表失败",sqlQuery->lastError().text());
        return false;
    }

    sql="CREATE TABLE IF NOT EXISTS history_lists("
          "id INTEGER PRIMARY KEY AUTOINCREMENT,"
          "song_name TEXT NOT NULL,"
          "singer_name TEXT,"
          "hash TEXT,"
          "play_count INTEGER DEFAULT 1,"
          "last_played DATETIME DEFAULT CURRENT_TIMESTAMP)";

    if(!sqlQuery->exec(sql)){
        QMessageBox::critical(nullptr,"创建历史播放表失败",sqlQuery->lastError().text());
        return false;
    }
    return true;
}
