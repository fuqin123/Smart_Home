#include "mqttconnection.h"

MqttConnection::MqttConnection(QObject *parent) : QObject(parent)
{
    // 初始化阿里云mqtt连接
    initmqttclient();
    // 绑定状态更新以及发送函数
    connect(m_globalDataManager,&GlobalDataManager::livingroomDataChanged,this,&MqttConnection::publishdata);
    connect(m_globalDataManager,&GlobalDataManager::bedroomDataChanged,this,&MqttConnection::publishdata);
    connect(m_globalDataManager,&GlobalDataManager::kitchenDataChanged,this,&MqttConnection::publishdata);
    connect(m_globalDataManager,&GlobalDataManager::bathroomDataChanged,this,&MqttConnection::publishdata);
    connect(m_globalDataManager,&GlobalDataManager::studyDataChanged,this,&MqttConnection::publishdata);
                
    connect(m_client, &QMqttClient::connected, this, [this]() {
        //qDebug() << "MQTT已连接，开始订阅主题";
        // 在这里执行订阅操作
        auto subscription = m_client->subscribe(QString(topic));
        // 绑定接收消息函数
        if (subscription) {
            QObject::connect(subscription, &QMqttSubscription::messageReceived, 
                            this, &MqttConnection::subscribeTopic);
        } else {
            qWarning() << "订阅失败: 无法创建订阅对象,检查MQTT连接状态";
        }
    });
}

// 析构函数
MqttConnection::~MqttConnection()
{
    delete m_client;
}


// 初始化mqtt连接
void MqttConnection::initmqttclient()
{
    m_mqttHostname = "iot-06z00az6dhesfug.mqtt.iothub.aliyuncs.com";
    m_mqttPort = 1883;
    m_username = "device_home&k29t59WQD9n";
    m_password = "8c7f594cde3dcdb64cc8b67308b4173153fdca8d9ac880166f2880cfa23c7ab5";
    m_clientId = "k29t59WQD9n.device_home|securemode=2,signmethod=hmacsha256,timestamp=1765006240061|";
    topic = "/k29t59WQD9n/device_home/user/get";

    m_client = new QMqttClient(this);
    m_client->setHostname(m_mqttHostname);
    m_client->setPort(m_mqttPort);
    m_client->setUsername(m_username);
    m_client->setPassword(m_password);
    m_client->setClientId(m_clientId);

    // 判断连接成功
    QObject::connect(m_client, &QMqttClient::connected, this, [this]() {
        qDebug() << "Connected to MQTT broker";
    });
    // 开始连接
    m_client->connectToHost();
}

// 消息发送
void MqttConnection::publishdata(QString roomName,bool isOn,QString deviceId,int centertext)
{
    // 判断设备是否打开,如果打开则发送消息
    if(isUpdatingFromRemote && (centertext > 0))
    {
        // 获取当前设备的属性
        //QJsonDocument doc = Buildjsondata(roomName,isOn,deviceId,centertext);
        // 同时获取房间的温湿度一并更新
        QJsonObject doc;
            // 先获取温湿度
        QVariantList list = m_globalDataManager->m_roomData[roomName]["funData"].toList();
        // 获取基础的每个界面的温湿度以及亮度
        QVariantMap item  = list[0].toMap();
        QString value = item["value"].toString();
        int temperature = std::stoi(value.toStdString());   
        item = list[1].toMap();
        value = item["value"].toString();
        int humidity = std::stoi(value.toStdString());
        doc["from"] = "device_home";
        doc["room"] = roomName;
        doc["temperature"] = temperature;
        doc["humidity"] = humidity;
        doc["device"] = deviceId;
        doc["state"] = isOn;
        doc["value"] = centertext;
        QJsonDocument jsonDoc(doc);
        QByteArray jsonData = jsonDoc.toJson(QJsonDocument::Compact);
        QString json = QString::fromUtf8(jsonData);

        qDebug() << "json:" << json;
        m_client->publish(QString("/k29t59WQD9n/device_home/user/update"), jsonData); // 直接用 QByteArray 发送更高效
    }
    else
    {
        //qDebug() << deviceId << "is" << isOn;
    }
    //qDebug() << "publishdata"<<roomName<<isOn<<deviceId;
}

// 处理订阅到的消息
void MqttConnection::subscribeTopic(const QMqttMessage &message)
{
    QString payloadStr = QString::fromUtf8(message.payload());
    //qDebug() << "Received message:" << payloadStr;
    isUpdatingFromRemote = false;
    // 2. 解析 JSON
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(message.payload(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        qWarning() << "JSON parse error:" << parseError.errorString();
        return;
    }

    if (!doc.isObject()) {
        qWarning() << "JSON is not an object";
        return;
    }
    QJsonObject obj = doc.object();

    // 3. 安全提取字段
    QString from;
    QString room;
    QString device;
    bool state = false;
    int value;
    from = obj["from"].toString();
    room = obj["room"].toString();
    device = obj["device"].toString();
    state = obj["state"].toBool();
    value = obj["value"].toInt();
    qDebug() << "from:" << from << "room:" << room << "device:" << device << "state:" << state << "value:" << value;
    // 转发数消息处理
    if(from == "app_home")
    {
        // 处理设备状态更新
        if(room == "livingroom" || room == "bedroom" || room == "kitchen" || room == "bathroom" || room == "study")
        {
            // 更新全局数据
            QVariantList deviceList = m_globalDataManager->m_roomData[room]["deviceList"].toList();
            for(int i = 0; i < deviceList.size(); ++i)
            {
                QVariantMap devicemap = deviceList[i].toMap();
                if(devicemap["deviceId"] == device)
                {
                    devicemap["isOn"] = state;
                    devicemap["centertext"] = value;
                    deviceList[i] = devicemap;
                    qDebug() << "devicemap:" << devicemap;
                    m_globalDataManager->m_roomData[room]["deviceList"] = deviceList;
                    break;
                }
            }
            //qDebug() << "emit m_globalDataManager->livingroomDataChanged";
            emit m_globalDataManager->livingroomDataChanged(room, state, device,value);

        }
    }
    isUpdatingFromRemote = true;
}


// json数据处理构建函数
QJsonDocument MqttConnection::Buildjsondata(QString roomName,bool isOn,QString deviceId,int centertext)
{
    // 先获取温湿度
    QVariantList list = m_globalDataManager->m_roomData[roomName]["funData"].toList();
    QJsonObject params;

    // 获取基础的每个界面的温湿度以及亮度
    QVariantMap item  = list[0].toMap();
    QString value = item["value"].toString();
    int temperature = std::stoi(value.toStdString());   
    item = list[1].toMap();
    value = item["value"].toString();
    int humidity = std::stoi(value.toStdString());

    // 添加数据的来源
    params["from"] = "device_home";
    // 修改当前房间的温湿度
    params[roomName + ":temperature"] = temperature;
    params[roomName + ":humidity"] = humidity;

    // 设备状态
    list = m_globalDataManager->m_roomData[roomName]["deviceList"].toList();
    item = list[0].toMap();
    int brightness = item["centertext"].toInt();
    params[roomName + ":brightness"] = brightness;
    // 获取房间特殊设备的状态信息
    if(roomName == "livingroom" || roomName == "bedroom" || roomName == "study")
    {
        item = list[1].toMap();
        int air = item["centertext"].toInt();
        params[roomName + ":air"] = air;
        item = list[2].toMap();
        int curtain = item["centertext"].toInt();
        params[roomName + ":curtain"] = curtain;
    }else if(roomName == "kitchen")
    {
        item = list[1].toMap();
        int air = item["centertext"].toInt();
        params[roomName + ":air"] = air;
        item = list[2].toMap();
        int exhaust_fan = item["centertext"].toInt();
        params[roomName + ":exhaust_fan"] = exhaust_fan;
    }else if(roomName == "bathroom")
    {
        item = list[3].toMap();
        int fan = item["centertext"].toInt();
        params[roomName + ":fan"] = fan;
    }
    QJsonObject root;
    root["params"] = params;

    QJsonDocument doc(root);
    
    return doc;
}
//
