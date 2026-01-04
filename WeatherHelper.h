#ifndef WEATHERHELPER_H
#define WEATHERHELPER_H
#include <QObject>
#include <QLabel>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>

class WeatherHelper : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString weather READ getweather NOTIFY weatherChanged)
    Q_PROPERTY(QString notice READ getnotice NOTIFY noticeChanged)
    Q_PROPERTY(QString area READ getarea NOTIFY areaChanged)
    Q_PROPERTY(QString quality READ getquality NOTIFY qualityChanged)

public:
    explicit WeatherHelper(QObject *parent = nullptr);
    void refresh();
    static WeatherHelper* instance();
    QString getweather() const;
    QString getnotice() const;
    QString getarea() const;
    QString getquality() const;

signals:
    void weatherReady(const QString &weather, const QString &notice);
    void weatherChanged() const;
    void noticeChanged() const;
    void areaChanged() const;
    void qualityChanged() const;

private slots:
    void onReply(QNetworkReply *reply);

public:
        QString weather;
        QString notice;
        QString area;
        QString quality;
private:
    static WeatherHelper* m_weather;
    QNetworkAccessManager mMgr;
    QTimer mTimer;

};

#endif // WEATHERHELPER_H
