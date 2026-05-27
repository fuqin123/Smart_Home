#include "WeatherHelper.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>   // ✅ 关键：添加这一行
#include <QNetworkReply>


WeatherHelper* WeatherHelper::m_weather = nullptr;

WeatherHelper* WeatherHelper::instance()
{
    if (!m_weather) {
        m_weather = new WeatherHelper();
    }
    return m_weather;
}

// 免费接口：重庆黔江城市码 101041300
//QUrl url("https://t.weather.itboy.net/api/weather/city/101271101");
WeatherHelper::WeatherHelper(QObject *parent)
    : QObject(parent)
{
    connect(&mMgr, &QNetworkAccessManager::finished,
            this, &WeatherHelper::onReply);

    // 30 分钟刷新一次（30*60*1000 ms）
    connect(&mTimer, &QTimer::timeout, this, &WeatherHelper::refresh);
    mTimer.setInterval(30*60*1000);
    mTimer.start();

    refresh();   // 启动立即抓一次
}

void WeatherHelper::refresh()
{
    QNetworkRequest Request;
    Request.setUrl(QUrl("http://t.weather.sojson.com/api/weather/city/101271101"));
    QSslConfiguration config = QSslConfiguration::defaultConfiguration();
    config.setProtocol(QSsl::AnyProtocol);
    config.setPeerVerifyMode(QSslSocket::VerifyNone);
    Request.setSslConfiguration(config);
    mMgr.get(Request);
}

void WeatherHelper::onReply(QNetworkReply *reply)
{
    //qDebug() << "onReply";
    if (reply->error() == QNetworkReply::NoError) {
        auto obj = QJsonDocument::fromJson(reply->readAll()).object();
        auto today = obj["data"].toObject()["forecast"].toArray().first().toObject();
        weather = today["type"].toString();   // 天气描述
        notice  = today["notice"].toString(); // 温馨提示
        area    = obj["cityInfo"].toObject()["city"].toString(); // 城市名称
        quality = obj["data"].toObject()["quality"].toString(); // 空气质量
        qDebug() << weather;
        qDebug() << notice;
        qDebug() << area;
        qDebug() << quality;
        //emit weatherReady(weather, notice);
        // 通知 QML 刷新
        emit weatherChanged();
        emit noticeChanged();
        emit areaChanged();
        emit qualityChanged();
    }else
    {
       qDebug() << "Network error:" << reply->errorString();
    }
    reply->deleteLater();
}


QString WeatherHelper::getweather() const
{
    return weather;
}

QString WeatherHelper::getnotice() const
{
    return notice;
}

QString WeatherHelper::getarea() const
{
    return area;
}

QString WeatherHelper::getquality() const
{
    return quality;
}
