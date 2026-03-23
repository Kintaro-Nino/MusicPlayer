#ifndef DATABASEHANDLE_H
#define DATABASEHANDLE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QList>
#include <QVariantMap>
#include <QMessageBox>
class DatabaseHandle : public QObject
{
    Q_OBJECT
public:
    explicit DatabaseHandle(QObject *parent = nullptr);
    ~DatabaseHandle();

    QSqlDatabase songsDatabase;
    QSqlQuery *sqlQuery;
    bool createTables();

    bool initDatabase();

    //搜索歌曲列表
    bool clearSearchMusicList();
    bool insertSearchMusicList(const QList<QVariantMap> &songInfo);
    QList<QVariantMap> getSearchMusicList();

    //播放历史列表
    bool clearHistoryMusicList();
    bool insertHistoryMusicList(const QVariantMap &songInfo);
    QList<QVariantMap> getHistoryMusicList();

    //判断歌曲是否已存在
    bool songExists(const QString &hash);
};

#endif // DATABASEHANDLE_H
