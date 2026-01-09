#include <QObject>
#include <QDebug>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <QVariant>
#include <QMap>
#include <QTimer>
#include <QThread>
#include <QStringList>
#include <QMediaPlayer>

#include "uart.h"
#include "GlobalDataManager.h"
class DeviceControl:public QObject
{
    Q_OBJECT
public:
    DeviceControl(QObject *parent = nullptr);
    ~DeviceControl();

public slots:
    void roomled(QString roomName,bool isOn,QString deviceId);
    void DeviceControlFunction(QString roomName,bool isOn,QString deviceId,int centertext);
    // 场景切换后获取所有设备的最新信息状态
    void getDeviceStatus(QString roomName);
    void ledcontrol(bool isOn);
    void voiceledcontrol(QByteArray data);
    void leduichange(QString roomName,bool isOn,QString deviceId,int centertext);
    void sht31control();
    void sg90control(QString roomName,bool isOn);
    void motorcontrol(QString roomName,bool isOn);
    void musiccontrol(QString roomName,bool isOn);
    // 数据更改工具函数
    void updateFunValue(GlobalDataManager *mgr,
                        const QString &room,
                        int index,
                        const QString &newValue);

private:
    GlobalDataManager *m_globalDataManager = GlobalDataManager::instance();

public:
    Uart *uart = new Uart();
    int ledfd = -1;
    int sht31fd = -1;
    int sg90fd = -1;
    int fan_fd = -1;
    QMediaPlayer *musicPlayer = new QMediaPlayer();
};