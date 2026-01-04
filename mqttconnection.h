#ifndef MQTT_CONNECTION_H
#define MQTT_CONNECTION_H

#include <QObject>
#include <mqtt/qmqttclient.h>
#include <QString>
#include <QDebug>
#include <QJsonObject>
#include <QJsonDocument>
#include <iostream>
#include "GlobalDataManager.h"
class MqttConnection : public QObject
{
    Q_OBJECT
public:
    explicit MqttConnection(QObject *parent = nullptr);
    ~MqttConnection();
    void initmqttclient();
    QJsonDocument Buildjsondata(QString roomName,bool isOn,QString deviceId,int centertext);
    void publishdata(QString roomName,bool isOn,QString deviceId,int centertext);
    void subscribeTopic(const QMqttMessage &message);
private:
    QString m_mqttHostname;
    int m_mqttPort;
    QString m_username;
    QString m_password;
    QString m_clientId;

    // 阿里云数据转发主题
    QString topic;
private:
    QMqttClient *m_client;
    // 标志位
    bool isUpdatingFromRemote = true;
    GlobalDataManager *m_globalDataManager = GlobalDataManager::instance();

};

#endif // MQTT_CONNECTION_H
