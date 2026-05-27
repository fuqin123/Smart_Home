#ifndef GLOBALDATAMANAGER_H
#define GLOBALDATAMANAGER_H

#include <QObject>
#include <QVariant>
#include <QMap>
#include <QDebug>
#include "sqlconnect.h"

class GlobalDataManager : public QObject
{
    Q_OBJECT
    
    // 所有房间的共享数据
    Q_PROPERTY(QVariant livingroomData READ livingroomData NOTIFY livingroomDataChanged)
    Q_PROPERTY(QVariant bedroomData READ bedroomData NOTIFY bedroomDataChanged)
    Q_PROPERTY(QVariant kitchenData READ kitchenData NOTIFY kitchenDataChanged)
    Q_PROPERTY(QVariant bathroomData READ bathroomData NOTIFY bathroomDataChanged)
    Q_PROPERTY(QVariant studyData READ studyData NOTIFY studyDataChanged)
    
    // 全局共享数据（设备状态、用户设置等）
/*     Q_PROPERTY(QVariant deviceStates READ deviceStates NOTIFY deviceStatesChanged)
    Q_PROPERTY(QVariant userSettings READ userSettings NOTIFY userSettingsChanged)
    Q_PROPERTY(QVariant weatherData READ weatherData NOTIFY weatherDataChanged) */

public:
    static GlobalDataManager* instance();
    
    // 各个房间数据的getter
    QVariant livingroomData() const;
    QVariant bedroomData() const;
    QVariant kitchenData() const;
    QVariant bathroomData() const;
    QVariant studyData() const;
    
    // 全局数据的getter
    QVariant deviceStates() const;
    QVariant userSettings() const;
    QVariant weatherData() const;
    
    // 更新设备控制数据
    //Q_INVOKABLE void updateDeviceState(const QString& deviceId, const QVariant& state);
    // 更新设备数据
    Q_INVOKABLE void updateDevicedata(const QString& roomName, const QVariantMap& state);
    
    // 场景切换设置设备属性函数
    Q_INVOKABLE void setDeviceAttributes(const QString& roomName, const QString& sceneName);

    // 更新数据的通用方法（Q_INVOKABLE）方便qml调用c++函数
    //Q_INVOKABLE void updateRoomData(const QString& roomName, const QVariant& data);
/*     Q_INVOKABLE void updateDeviceState(const QString& deviceId, const QVariant& state);
    Q_INVOKABLE void updateUserSetting(const QString& key, const QVariant& value);
    Q_INVOKABLE void updateWeatherData(const QVariant& data); */
    
    // 具体数据的便捷方法（Q_INVOKABLE）
/*     Q_INVOKABLE void updateTemperature(const QString& roomName, int temp);
    Q_INVOKABLE void updateHumidity(const QString& roomName, int humidity);
    Q_INVOKABLE void toggleDevice(const QString& deviceId, bool on); */

signals:
    void livingroomDataChanged(QString roomName,bool isOn,QString deviceId,int centertext);
    void livingroomdht11Changed();
    void bedroomDataChanged(QString roomName,bool isOn,QString deviceId,int centertext);
    void kitchenDataChanged(QString roomName,bool isOn,QString deviceId,int centertext);
    void bathroomDataChanged(QString roomName,bool isOn,QString deviceId,int centertext);
    void studyDataChanged(QString roomName,bool isOn,QString deviceId,int centertext);
    void deviceStatesChanged();
    void userSettingsChanged();
    void weatherDataChanged();
    //void mqttsetRoomData(QString roomName, QString deviceId, bool state, int value);
public:
    explicit GlobalDataManager(QObject *parent = nullptr);
    static GlobalDataManager* m_instance;
    void initializeData();
    
    // 从数据库加载设备状态
    void loadDeviceStatesFromDB();
    
    QMap<QString, QVariantMap> m_roomData;  // 所有房间数据
    QVariantMap m_deviceStates;             // 设备状态
    QVariantMap m_userSettings;             // 用户设置
    QVariantMap m_weatherData;              // 天气数据
    
private:
    SqlConnect m_sqlConnect;  // 数据库连接对象
};

#endif // GLOBALDATAMANAGER_H