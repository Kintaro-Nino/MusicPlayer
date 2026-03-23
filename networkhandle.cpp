#include "networkhandle.h"

NetWorkHandle::NetWorkHandle(QObject *parent)
    : QObject{parent}
{
    networkManager=new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,this,&NetWorkHandle::onRequestFinished);
}

NetWorkHandle::~NetWorkHandle(){}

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

void NetWorkHandle::getSongDetail(const QString &audioId){
    QUrl url(downloadApiUrl);
    QUrlQuery urlQuery;

    QString clienttime=QString::number(QDateTime::currentMSecsSinceEpoch());
    urlQuery.addQueryItem("srcappid", "2919");
    urlQuery.addQueryItem("clientver", "20000");
    urlQuery.addQueryItem("clienttime", clienttime);
    urlQuery.addQueryItem("mid", "c7c5c52c6b0180bb590f86adfc6a3d9f");
    urlQuery.addQueryItem("uuid", "c7c5c52c6b0180bb590f86adfc6a3d9f");
    urlQuery.addQueryItem("dfid", "2UKyj52mWD344PHdeZ3HO92T");
    urlQuery.addQueryItem("appid", "1014");
    urlQuery.addQueryItem("platid", "4");
    urlQuery.addQueryItem("encode_album_audio_id", audioId);
    urlQuery.addQueryItem("token", "34d112728963a8e560d0c4beaa8052fdbbbd4242785a66a4a95ec37c9f416aa6");
    urlQuery.addQueryItem("userid", "2442654474");
    urlQuery.addQueryItem("signature", detailSignature(clienttime,audioId));

    url.setQuery(urlQuery);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/143.0.0.0 Safari/537.36 Edg/143.0.0.0");
    QNetworkReply *reply = networkManager->get(request);
    reply->setProperty("requestType","detail");
}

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
