#include "DeviceControl.h"
DeviceControl::DeviceControl(QObject *parent) : QObject(parent)
{
    // 创建线程接收语音模块的串口传输
    QThread* uartthread = new QThread();
    uart->moveToThread(uartthread);
    connect(uartthread,&QThread::started,uart,&Uart::readdata);
    connect(uartthread,&QThread::finished,uart,&Uart::deleteLater);
    connect(uartthread, &QThread::finished, uartthread, &QThread::deleteLater);
    // 启动线程
    uartthread->start();
    // 连接全局数据管理器的信号
    connect(m_globalDataManager,&GlobalDataManager::livingroomDataChanged,this,&DeviceControl::DeviceControlFunction);
    connect(m_globalDataManager,&GlobalDataManager::bedroomDataChanged,this,&DeviceControl::DeviceControlFunction);
    connect(m_globalDataManager,&GlobalDataManager::kitchenDataChanged,this,&DeviceControl::DeviceControlFunction);
    connect(m_globalDataManager,&GlobalDataManager::bathroomDataChanged,this,&DeviceControl::DeviceControlFunction);
    connect(m_globalDataManager,&GlobalDataManager::studyDataChanged,this,&DeviceControl::DeviceControlFunction);


    //connect(m_globalDataManager,&GlobalDataManager::livingroomDataChanged,this,&DeviceControl::sg90control);

    // 连接串口控制函数
    connect(uart,&Uart::ledchange,this,&DeviceControl::voiceledcontrol);
    // 初始化文件描述符
    ledfd = open("/dev/100ask_led", O_RDWR);
    sht31fd = open("/dev/sht31", O_RDWR);
    sg90fd = open("/dev/sg90",O_RDWR);
    fan_fd = open("/dev/fan",O_RDWR);
    // 设置音频文件
    musicPlayer->setMedia(QUrl::fromLocalFile("/mnt/music.mp3"));
    // 定时调用sht31获取数据
    QTimer *sht31Timer = new QTimer(this);
    connect(sht31Timer, &QTimer::timeout, this, &DeviceControl::sht31control);
    sht31Timer->setInterval( 0.5 * 60 * 1000); // 每10分钟调用一次
    sht31Timer->start();
}


DeviceControl::~DeviceControl()
{
    close(ledfd);
    close(sht31fd);
    close(sg90fd);
    close(fan_fd);
    qDebug() << "DeviceControl destroyed";
}


void DeviceControl::roomled(QString roomName,bool isOn,QString deviceId)
{
    qDebug() << __FILE__ << __LINE__ << __FUNCTION__;
    ledcontrol(isOn);
}

// led 控制函数
void DeviceControl::ledcontrol(bool isOn)
{
    //qDebug() << __FILE__ << __LINE__ << isOn;
    char buf[2];
    if(ledfd < 0)
    {
        perror("open");
        return;
    }
    // 前端的ui更改，响应硬件led控制
    if(isOn)
    {
        // 打开led,拉低电平
        buf[0] = 0;
        buf[1] = 0;
        write(ledfd,buf,2);
    }
    else
    {
        // 关闭led,拉高电平
        buf[0] = 0;
        buf[1] = 1;
        write(ledfd,buf,2);
    }
}

// 语音模块控制的led，并且发送信号更改前端的ui
void DeviceControl::voiceledcontrol(QByteArray data)
{
    if (data.size() < 3) return;

    qDebug() << "voiceledcontrol:data = " << data[0] << data[1] << data[2];

    QStringList roomNameList = {"livingroom", "bedroom", "kitchen", "bathroom", "study"};
    QStringList deviceIdList = {"Light", "air", "curtain", "music"};
    QStringList isOnList = {"false", "true"};

    int roomIndex = data[0] - '0';
    int isOnIndex = data[1] - '0';
    int deviceIndex = data[2] - '0';

    if (roomIndex < 0 || roomIndex >= roomNameList.size() ||
        deviceIndex < 0 || deviceIndex >= deviceIdList.size() ||
        isOnIndex < 0 || isOnIndex >= isOnList.size()) {
        qDebug() << "索引越界，忽略指令";
        return;
    }
    QString roomName = roomNameList[roomIndex];
    bool isOn = (isOnIndex == 1);  // "false"=0, "true"=1
    QString deviceId = deviceIdList[deviceIndex];
    int centertext = 0;
    // 获取语音输入设备的centertext值
    QVariantList list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
    for(int i = 0; i < list.size(); ++i)
    {
        QVariantMap map = list[i].toMap();
        if (map["deviceId"].toString() == deviceId) {
            centertext = map["centertext"].toInt();
        }
    }
    leduichange(roomName, isOn, deviceId,centertext);
}

// 更改前端led控制
void DeviceControl::leduichange(QString roomName,bool isOn,QString deviceId,int centertext)
{
    //qDebug() << "leduichange:data = " << data.toHex(' ') << "isOn = " << isOn;
    QVariantList list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
    for (int i = 0; i < list.size(); ++i) {
        QVariantMap map = list[i].toMap();
        if (map["deviceId"].toString() == deviceId) {
            map["isOn"] = isOn;
            list[i] = map;
            m_globalDataManager->m_roomData[roomName]["deviceList"] = list;
            emit m_globalDataManager->livingroomDataChanged(roomName, isOn, deviceId,centertext);
        }
    }
}



// 温湿度数据获取，通过所有房间界面
void DeviceControl::sht31control()
{
    //qDebug() << __FILE__ << __LINE__ << __FUNCTION__;
    if(sht31fd < 0)
    {
        perror("open");
        return;
    }
    // 读取sht31数据
    uint16_t buf[2];
    // 从sht31读取数据
    read(sht31fd,buf,sizeof(buf));
    float tem = -45.0f + (175.0f * buf[0] / 65535.0f);
    float hum = 100.0f * buf[1] / 65535.0f;
    QString temp = QString::number(int(tem)) + "℃";
    QString humi = QString::number(int(hum)) + "%";

    updateFunValue(m_globalDataManager, "livingroom", 0, temp);
/*     updateFunValue(m_globalDataManager, "bedroom",   0, temp);
    updateFunValue(m_globalDataManager, "kitchen",   0, temp);
    updateFunValue(m_globalDataManager, "bathroom",  0, temp);
    updateFunValue(m_globalDataManager, "study",     0, temp); */

    updateFunValue(m_globalDataManager, "livingroom", 1, humi);
/*     updateFunValue(m_globalDataManager, "bedroom",   1, humi);
    updateFunValue(m_globalDataManager, "kitchen",   1, humi);
    updateFunValue(m_globalDataManager, "bathroom",  1, humi);
    updateFunValue(m_globalDataManager, "study",     1, humi); */

    //qDebug() << temp << humi;
    //qDebug() << m_globalDataManager->m_roomData["livingroom"]["funData"].toList()[0].toMap()["value"];
    //qDebug() << m_globalDataManager->m_roomData["livingroom"]["funData"].toList()[1].toMap()["value"];
    emit m_globalDataManager->livingroomDataChanged("livingroom",true,"sht31",-1);
    //emit m_globalDataManager->livingroomdht11Changed();
}

// 数据更改工具函数
void DeviceControl::updateFunValue(GlobalDataManager *mgr,
                    const QString &room,
                    int index,
                    const QString &newValue)
{
    QVariantList list = mgr->m_roomData[room]["funData"].toList();
    QVariantMap item  = list[index].toMap();
    item["value"] = newValue;
    list[index] = item;
    mgr->m_roomData[room]["funData"] = list;
}

// 舵机窗帘控制
void DeviceControl::sg90control(QString roomName,bool isOn)
{
    if(sg90fd < 0)
    {
        perror("open");
        return;
    }
    // 获取前端舵机的数值
    QVariantList list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
    // 获取房间灯的信息
    QVariantMap item  = list[2].toMap();
    int angle = item["centertext"].toInt() * 2;
    if(isOn)
    {
       // 写入角度
        //qDebug() << angle;
        unsigned char buf[1];
        if(angle > 180)
        {
            angle = 180;
        }
        buf[0] = (unsigned char)angle;
        write(sg90fd,buf,1);
    }else{
        return;
    }
}
// 风扇控制
void DeviceControl::motorcontrol(QString roomName,bool isOn)
{
    if(fan_fd < 0)
    {
        perror("open");
        return;
    }
    
    // 获取前端风扇的数值（单一客厅空调测试，speed不超过30）
    QVariantList list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
    // 获取房间风扇的信息
    QVariantMap item  = list[1].toMap();
    int speed = item["centertext"].toInt();
    if(isOn)
    {   
        // 写入速度
        //qDebug() << "风扇也打开" << speed;
        unsigned char buf[1]; 
        buf[0] = (unsigned char)speed;
        write(fan_fd,buf,1);
    }else{
        // 关闭风扇写入0
        //qDebug() << "风扇也关闭";
        unsigned char buf[1];
        buf[0] = 0;
        write(fan_fd,buf,1);
        return;
    }
}

// 音乐播放设置
void DeviceControl::musiccontrol(QString roomName,bool isOn)
{
    if(isOn)
    {
        // 打开播放器获取音量大小
        QVariantList list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
        // 获取房间风扇的信息
        QVariantMap item  = list[3].toMap();
        int volume = item["centertext"].toInt();
        musicPlayer->setVolume(volume);
        //qDebug() << "musicPlayer->volume:" << musicPlayer->volume();
        if(!musicPlayer->state())
        {
            musicPlayer->play();
            qDebug() << "音乐播放";
        }
    }else{
        musicPlayer->stop();
        qDebug() << "音乐停止";
    }
}


// 设备控制函数,获取对应房间的信息
void DeviceControl::DeviceControlFunction(QString roomName,bool isOn,QString deviceId,int centertext)
{
    //qDebug() << roomName << deviceId;
    if(deviceId == "Light")
    {
        ledcontrol(isOn);
    }
    else if(deviceId == "curtain")
    {
        sg90control(roomName,isOn);
    }
    else if(deviceId == "air")
    {
        motorcontrol(roomName,isOn);
    }
    else if(deviceId == "music")
    {
        musiccontrol(roomName,isOn);
    }
    else
    {
        // 非设备控制触发的状态更新，场景切换触发的状态更新。
        if(isOn)
        {
            getDeviceStatus(roomName);
        }
    }
}

// 场景切换后获取所有设备的最新信息状态
void DeviceControl::getDeviceStatus(QString roomName)
{
    // 获取房间所有设备的信息
    QVariantList list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
    // 获取房间灯的信息
    QVariantMap item  = list[0].toMap();
    bool isOn = item["isOn"].toBool();
    ledcontrol(isOn);
    // 获取房间窗帘的信息
    item  = list[2].toMap();
    isOn = item["isOn"].toBool();
    sg90control(roomName,isOn);
    // 获取房间风扇的信息
    item  = list[1].toMap();
    isOn = item["isOn"].toBool();
    motorcontrol(roomName,isOn);
}
