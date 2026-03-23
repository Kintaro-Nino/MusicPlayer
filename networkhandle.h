#ifndef NETWORKHANDLE_H
#define NETWORKHANDLE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QUrlQuery>
#include <QEventLoop>
#include <QMessageBox>
class NetWorkHandle : public QObject
{
    Q_OBJECT
public:
    explicit NetWorkHandle(QObject *parent = nullptr);
    ~NetWorkHandle();

    void searchSongs(const QString &keyword,int page=1,int pageSize=20);
    void getSongDetail(const QString &audioId);

signals:
    void searchFinished(const QList<QVariantMap> &songs);
    void songDetailFinished(const QVariantMap &songDetail);

private slots:
    void onRequestFinished(QNetworkReply *reply);

private:
    const QString searchApiUrl="https://complexsearch.kugou.com/v2/search/song?";
    const QString downloadApiUrl="https://wwwapi.kugou.com/play/songinfo?";
    QNetworkAccessManager *networkManager;

    QList<QVariantMap> parseSearch(const QByteArray &data);
    QVariantMap parseSongDetail(const QByteArray &data);
    QString searchSignature(QString clienttime, QString keyword);
    QString detailSignature(QString clienttime, QString audioId);
};

#endif // NETWORKHANDLE_H
