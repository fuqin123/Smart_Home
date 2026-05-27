#include "GlobalDataManager.h"
#include <QDebug>

GlobalDataManager* GlobalDataManager::m_instance = nullptr;
GlobalDataManager* GlobalDataManager::instance()
{
    if (!m_instance) {
        m_instance = new GlobalDataManager();
    }
    return m_instance;
}

GlobalDataManager::GlobalDataManager(QObject *parent) : QObject(parent)
{
    initializeData();
}

void GlobalDataManager::initializeData()
{
    // 初始化客厅数据(Map存储数据)
    m_roomData["livingroom"] = {
        {"funData", QVariantList{
            QVariantMap{{"icon", "qrc:/icon/wendu.svg"}, {"title", "当前温度"}, {"value", "25℃"}, {"iconcolor", "#DBEAFE"}},
            QVariantMap{{"icon", "qrc:/icon/shidu.svg"}, {"title", "当前湿度"}, {"value", "52%"}, {"iconcolor", "#D9F8E3"}},
            QVariantMap{{"icon", "qrc:/icon/chatou.svg"}, {"title", "活跃设备"}, {"value", "4台"}, {"iconcolor", "#F1E6FD"}}
        }},
        {"sceneList", QVariantList{
            QVariantMap{{"text", "回家模式"}, {"icon", "qrc:/icon/dengpao.svg"}, {"color", "#FEF9C3"},{"isOn", false},{"statusText", "未启用"}},
            QVariantMap{{"text", "观影模式"}, {"icon", "qrc:/icon/guanying-close.svg"}, {"color", "#DBEAFE"},{"isOn", false},{"statusText", "未启用"}},
            QVariantMap{{"text", "睡眠模式"}, {"icon", "qrc:/icon/bed.svg"}, {"color", "#FEF3C7"},{"isOn", false},{"statusText", "未启用"}},
            QVariantMap{{"text", "阅读模式"}, {"icon", "qrc:/icon/1.svg"}, {"color", "#DCFCE7"},{"isOn", false},{"statusText", "未启用"}},
            QVariantMap{{"text", "娱乐模式"}, {"icon", "qrc:/icon/yule.svg"}, {"color", "#F3E8FF"},{"isOn", false},{"statusText", "未启用"}},
            QVariantMap{{"text", "夜间模式"}, {"icon", "qrc:/icon/yejianmoshi.svg"}, {"color", "#FEE2E2"},{"isOn", false},{"statusText", "未启用"}}
        }},
        {"deviceList", QVariantList{ 
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/dengpao.svg"}, {"iconcolor", "#FEF9C3"},{"name", "主灯"},{"centertext", 50},{"isOn", false},{"deviceId", "Light"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/xuehua.svg"}, {"iconcolor", "#DBEAFE"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 25},{"suffix", "℃"},{"name", "空调"},{"isOn", false},{"deviceId", "air"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/chuanglian.svg"}, {"iconcolor", "#FEF3C7"},{"name", "窗帘"},{"centertext", 50},{"isOn", false},{"deviceId", "curtain"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/yinle.svg"}, {"iconcolor", "#F3E8FF"},{"name", "音乐"},{"centertext", 50},{"isOn", false},{"deviceId", "music"}}
        }}
    };
    
    // 初始化卧室数据（结构类似）
    m_roomData["bedroom"] = {
        {"funData", QVariantList{
            QVariantMap{{"icon", "qrc:/icon/wendu.svg"}, {"title", "当前温度"}, {"value", "23℃"}, {"iconcolor", "#DBEAFE"}},
            QVariantMap{{"icon", "qrc:/icon/shidu.svg"}, {"title", "当前湿度"}, {"value", "55%"}, {"iconcolor", "#D9F8E3"}},
            QVariantMap{{"icon", "qrc:/icon/chatou.svg"}, {"title", "活跃设备"}, {"value", "5台"}, {"iconcolor", "#F1E6FD"}}
        }},
        {"sceneList", QVariantList{
            QVariantMap{{"text", "观影模式"}, {"icon", "qrc:/icon/guanying-close.svg"}, {"color", "#DBEAFE"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "睡眠模式"}, {"icon", "qrc:/icon/bed.svg"}, {"color", "#FEF3C7"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "阅读模式"}, {"icon", "qrc:/icon/1.svg"}, {"color", "#DCFCE7"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "夜间模式"}, {"icon", "qrc:/icon/yejianmoshi.svg"}, {"color", "#FEE2E2"}, {"isOn", false}, {"statusText", "未启用"}}
        }},
        {"deviceList", QVariantList{ 
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/dengpao.svg"}, {"iconcolor", "#FEF9C3"},{"name", "主灯"},{"centertext", 50},{"isOn", false},{"deviceId", "Light"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/xuehua.svg"}, {"iconcolor", "#DBEAFE"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 25},{"suffix", "℃"},{"name", "空调"},{"isOn", false},{"deviceId", "air"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/chuanglian.svg"}, {"iconcolor", "#FEF3C7"},{"name", "窗帘"},{"centertext", 50},{"isOn", false},{"deviceId", "curtain"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/yinle.svg"}, {"iconcolor", "#F3E8FF"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 0},{"suffix", ""},{"name", "音乐"},{"isOn", false},{"deviceId", "music"}}
        }}
    };

    // 初始化厨房数据（结构类似）
    m_roomData["kitchen"] = {
        {"funData", QVariantList{
            QVariantMap{{"icon", "qrc:/icon/wendu.svg"}, {"title", "当前温度"}, {"value", "22℃"}, {"iconcolor", "#DBEAFE"}},
            QVariantMap{{"icon", "qrc:/icon/shidu.svg"}, {"title", "当前湿度"}, {"value", "60%"}, {"iconcolor", "#D9F8E3"}},
            QVariantMap{{"icon", "qrc:/icon/chatou.svg"}, {"title", "活跃设备"}, {"value", "3台"}, {"iconcolor", "#F1E6FD"}}
        }},
        {"sceneList", QVariantList{
            QVariantMap{{"text", "烹饪模式"}, {"icon", "qrc:/icon/pengrenzhong.svg"}, {"color", "#FEF9C3"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "用餐模式"}, {"icon", "qrc:/icon/a-036_yongcan.svg"}, {"color", "#DBEAFE"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "清洁模式"}, {"icon", "qrc:/icon/qingjie.svg"}, {"color", "#FEF3C7"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "节能模式"}, {"icon", "qrc:/icon/huanbaozhuangxiu.svg"}, {"color", "#DCFCE7"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "约会模式"}, {"icon", "qrc:/icon/lazhu.svg"}, {"color", "#F3E8FF"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "夜间模式"}, {"icon", "qrc:/icon/yejianmoshi.svg"}, {"color", "#FEE2E2"}, {"isOn", false}, {"statusText", "未启用"}} 
        }},
        {"deviceList", QVariantList{ 
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/dengpao.svg"}, {"iconcolor", "#FEF9C3"},{"name", "主灯"},{"centertext", 50},{"isOn", false},{"deviceId", "Light"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/bingxiang.svg"}, {"iconcolor", "#DBEAFE"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 25},{"suffix", "℃"},{"name", "冰箱"},{"isOn", false},{"deviceId", "bingxiang"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/paifengshan.svg"}, {"iconcolor", "#FEF3C7"},{"name", "排风扇"},{"centertext", 50},{"isOn", false},{"deviceId", "fengshan"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/kaoxiang.svg"}, {"iconcolor", "#F3E8FF"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 180},{"suffix", "℃"},{"name", "烤箱"},{"isOn", false},{"deviceId", "music"}}
        }}
    };

    // 浴室
    m_roomData["bathroom"] = {
        {"funData", QVariantList{
            QVariantMap{{"icon", "qrc:/icon/wendu.svg"}, {"title", "当前温度"}, {"value", "24℃"}, {"iconcolor", "#DBEAFE"}},
            QVariantMap{{"icon", "qrc:/icon/shidu.svg"}, {"title", "当前湿度"}, {"value", "58%"}, {"iconcolor", "#D9F8E3"}},
            QVariantMap{{"icon", "qrc:/icon/chatou.svg"}, {"title", "活跃设备"}, {"value", "2台"}, {"iconcolor", "#F1E6FD"}}
        }},
        {"sceneList", QVariantList{
            QVariantMap{{"text", "沐浴模式"}, {"icon", "qrc:/icon/pengrenzhong.svg"}, {"color", "#FEF9C3"}, {"isOn", false}, {"statusText", "未启用"}},  
            QVariantMap{{"text", "洗漱模式"}, {"icon", "qrc:/icon/a-036_yongcan.svg"}, {"color","#DBEAFE"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "清洁模式"}, {"icon", "qrc:/icon/qingjie.svg"}, {"color", "#FEF3C7"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "节能模式"}, {"icon", "qrc:/icon/huanbaozhuangxiu.svg"}, {"color", "#DCFCE7"}, {"isOn", false}, {"statusText", "未启用"}} 
        }},
        {"deviceList", QVariantList{ 
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/dengpao.svg"}, {"iconcolor", "#FEF3C7"},{"name", "主灯"},{"centertext", 50},{"isOn", false},{"deviceId", "Light"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/dengpao.svg"}, {"iconcolor", "#FEF3C7"},{"name", "暖灯"},{"centertext", 50},{"isOn", false},{"deviceId", "nuandeng"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/chuanglian.svg"}, {"iconcolor", "#FEF9C3"},{"name", "窗户"},{"centertext", 50},{"isOn", false},{"deviceId", "curtain"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/paifengshan.svg"}, {"iconcolor", "#FEF9C3"},{"name", "排风扇"},{"centertext", 50},{"isOn", false},{"deviceId", "fengshan"}},
        }}
    };

    // 书房
    m_roomData["study"] = {
        {"funData", QVariantList{
            QVariantMap{{"icon", "qrc:/icon/wendu.svg"}, {"title", "当前温度"}, {"value", "22℃"}, {"iconcolor", "#DBEAFE"}},
            QVariantMap{{"icon", "qrc:/icon/shidu.svg"}, {"title", "当前湿度"}, {"value", "60%"}, {"iconcolor", "#D9F8E3"}},
            QVariantMap{{"icon", "qrc:/icon/chatou.svg"}, {"title", "活跃设备"}, {"value", "3台"}, {"iconcolor", "#F1E6FD"}}
        }},
        {"sceneList", QVariantList{
            QVariantMap{{"text", "回家模式"}, {"icon", "qrc:/icon/dengpao.svg"}, {"color", "#FEF9C3"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "阅读模式"}, {"icon", "qrc:/icon/1.svg"}, {"color","#DCFCE7"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "娱乐模式"}, {"icon", "qrc:/icon/yule.svg"}, {"color", "#F3E8FF"}, {"isOn", false}, {"statusText", "未启用"}},
            QVariantMap{{"text", "夜间模式"}, {"icon", "qrc:/icon/yejianmoshi.svg"}, {"color", "#FEE2E2"}, {"isOn", false}, {"statusText", "未启用"}} 
        }},
        {"deviceList", QVariantList{ 
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/dengpao.svg"}, {"iconcolor", "#FEF9C3"},{"name", "主灯"},{"centertext", 50},{"isOn", false},{"deviceId", "Light"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/xuehua.svg"}, {"iconcolor", "#DBEAFE"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 25},{"suffix", "℃"},{"name", "空调"},{"isOn", false},{"deviceId", "air"}},
            QVariantMap{{"type", "SliderCard"},{"icon", "qrc:/icon/chuanglian.svg"}, {"iconcolor", "#FEF3C7"},{"name", "窗帘"},{"centertext", 50},{"isOn", false},{"deviceId", "curtain"}},
            QVariantMap{{"type", "ButtonCard"},{"icon", "qrc:/icon/yinle.svg"}, {"iconcolor", "#F3E8FF"},{"lbuttontext", "-"},{"rbuttontext", "+"},{"centertext", 0},{"suffix", ""},{"name", "音乐"},{"isOn", false},{"deviceId", "music"}}
        }}
    };
    
    // 从数据库加载设备状态，替换初始数据
    loadDeviceStatesFromDB();
   
   // 初始化设备状态
/*     m_deviceStates = {
        {"livingroom.light", true},
        {"livingroom.ac", 25},
        {"bedroom.light", false},
        {"bedroom.ac", 23}
    };
   // 初始化用户设置
    m_userSettings = {
        {"theme", "light"},
        {"language", "zh-CN"},
        {"temperatureUnit", "celsius"}
    };
    
    // 初始化天气数据
    m_weatherData = {
        {"temperature", 26},
        {"humidity", 60},
        {"description", "晴"},
        {"city", "北京市"}
    }; */
}

// Getter 方法的实现
QVariant GlobalDataManager::livingroomData() const {return m_roomData["livingroom"]; }
QVariant GlobalDataManager::bedroomData() const {return m_roomData["bedroom"]; }
QVariant GlobalDataManager::kitchenData() const { return m_roomData["kitchen"]; }
QVariant GlobalDataManager::bathroomData() const { return m_roomData["bathroom"]; }
QVariant GlobalDataManager::studyData() const { return m_roomData["study"]; }

/* QVariant GlobalDataManager::deviceStates() const { return m_deviceStates; }
QVariant GlobalDataManager::userSettings() const { return m_userSettings; }
QVariant GlobalDataManager::weatherData() const { return m_weatherData; } */

// 从数据库加载设备状态
void GlobalDataManager::loadDeviceStatesFromDB()
{
    qDebug() << "Loading device states from database...";
    
    QStringList roomNames = {"livingroom", "bedroom", "kitchen", "bathroom", "study"};
    
    for (const QString& roomName : roomNames) {
        // 从数据库加载该房间的设备状态
        QVariantList savedStates = m_sqlConnect.loadDeviceList(roomName);
        
        if (savedStates.isEmpty()) {
            qDebug() << "No saved states for room:" << roomName;
            continue;
        }
        
        // 获取当前房间的设备列表
        QVariantMap roomData = m_roomData[roomName];
        QVariantList deviceList = roomData["deviceList"].toList();
        
        // 遍历保存的状态，更新设备列表
        for (const QVariant& stateVariant : savedStates) {
            QVariantMap state = stateVariant.toMap();
            QString deviceId = state["deviceId"].toString();
            bool isOn = state["isOn"].toBool();
            int centertext = state["centertext"].toInt();
            
            // 在设备列表中查找匹配的设备
            for (int i = 0; i < deviceList.size(); ++i) {
                QVariantMap device = deviceList[i].toMap();
                if (device["deviceId"] == deviceId) {
                    // 更新设备状态
                    device["isOn"] = isOn;
                    device["centertext"] = centertext;
                    deviceList[i] = device;
                    qDebug() << "Loaded state for" << roomName << deviceId 
                             << "isOn:" << isOn << "centertext:" << centertext;
                    break;
                }
            }
        }
        
        // 更新房间数据
        roomData["deviceList"] = deviceList;
        m_roomData[roomName] = roomData;
    }
    
    qDebug() << "Device states loaded from database successfully";
}


// 更新设备数据
void GlobalDataManager::updateDevicedata(const QString& roomName, const QVariantMap& state)
{
    //qDebug() << "updateDevicedata:" << roomName << state["isOn"] << state["statusText"];
    if (m_roomData.contains(roomName)) {

        // 获取对应房间的数据
        QVariantMap roomData = m_roomData[roomName];
        bool isOn;
        QString deviceId;
        int centertext;
        // 获取对应房间的设备变量数据
        QVariantList deviceList = roomData["deviceList"].toList();
        QVariantList sceneList = roomData["sceneList"].toList();
        // 遍历设备列表，更新匹配的设备状态
        for (int i = 0; i < deviceList.size(); ++i) {
            QVariantMap device = deviceList[i].toMap();
            if (device["deviceId"] == state["deviceId"]) {
                // 更新设备状态(对于不同的状态需要添加对应的更改)
                device["isOn"] = state["isOn"];
                device["centertext"] = state["centertext"];
                isOn = device["isOn"].toBool();
                deviceId = device["deviceId"].toString();
                centertext = device["centertext"].toInt();
                deviceList[i] = device;
                roomData["deviceList"] = deviceList;
                m_roomData[roomName] = roomData;
                
                // 保存设备状态到数据库
                m_sqlConnect.saveDeviceList(roomName, deviceList);
                break;
            }
        }
        
        // 遍历场景列表，更新匹配的场景状态
        for (int i = 0; i < sceneList.size(); ++i) {
            QVariantMap scene = sceneList[i].toMap();
            if (scene["text"] == state["text"]) {
                // 更新场景状态 并且调用设备属性设置
                scene["isOn"] = state["isOn"];
                scene["statusText"] = state["statusText"];
                isOn = scene["isOn"].toBool();
                deviceId = scene["deviceId"].toString();
                sceneList[i] = scene;
                // 回复其他为初始状态
                for (int j = 0; j < sceneList.size(); ++j) {
                    if (j != i) {
                        QVariantMap otherScene = sceneList[j].toMap();
                        otherScene["isOn"] = false;
                        otherScene["statusText"] = "未启用";
                        sceneList[j] = otherScene;
                    }
                }
                 // 调用设备属性设置函数
                roomData["sceneList"] = sceneList;
                m_roomData[roomName] = roomData;
                setDeviceAttributes(roomName, scene["text"].toString());
                break;
            }
        }
        // 更新对应的房间信号,更新成功发送信号
        if (roomName == "livingroom") emit livingroomDataChanged(roomName,isOn,deviceId,centertext);
        else if (roomName == "bedroom") emit bedroomDataChanged(roomName,isOn,deviceId,centertext);
        else if(roomName == "kitchen") emit kitchenDataChanged(roomName,isOn,deviceId,centertext);
        else if(roomName == "bathroom") emit bathroomDataChanged(roomName,isOn,deviceId,centertext);
        else if(roomName == "study") emit studyDataChanged(roomName,isOn,deviceId,centertext);
    }
}



// 更新方法的实现
/* void GlobalDataManager::updateRoomData(const QString& roomName, const QVariant& data)
{
    if (m_roomData.contains(roomName)) {
        m_roomData[roomName] = data.toMap();
        
        // 发出对应的信号
        if (roomName == "livingroom") emit livingroomDataChanged();
        else if (roomName == "bedroom") emit bedroomDataChanged();
        else if (roomName == "kitchen") emit kitchenDataChanged();
        else if (roomName == "bathroom") emit bathroomDataChanged();
        else if (roomName == "study") emit studyDataChanged();
    }
} */

/* void GlobalDataManager::updateDeviceState(const QString& deviceId, const QVariant& state)
{
    m_deviceStates[deviceId] = state;
    emit deviceStatesChanged();
} */

/* void GlobalDataManager::updateTemperature(const QString& roomName, int temp)
{
    if (m_roomData.contains(roomName)) {
        QVariantMap roomData = m_roomData[roomName];
        QVariantList funData = roomData["funData"].toList();
        
        if (funData.size() > 0) {
            QVariantMap tempData = funData[0].toMap();
            tempData["value"] = QString("%1℃").arg(temp);
            funData[0] = tempData;
            roomData["funData"] = funData;
            m_roomData[roomName] = roomData;
            
            // 更新对应的房间信号
            if (roomName == "livingroom") emit livingroomDataChanged();
            else if (roomName == "bedroom") emit bedroomDataChanged();
        }
    }
} */


// 设置设备属性
void GlobalDataManager::setDeviceAttributes(const QString& roomName, const QString& sceneName)
{
    //qDebug() << "setDeviceAttributes:" << roomName << sceneName;
    if(m_roomData.contains(roomName))
    {
        // 获取设备列表
        QVariantList deviceList = m_roomData[roomName]["deviceList"].toList();
        if(sceneName == "回家模式")
        {
            for(int i = 0; i < deviceList.size(); ++i)
            {
                QVariantMap device = deviceList[i].toMap();
                if(device["type"] == "SliderCard")
                {
                        device["isOn"] = true;
                        device["centertext"] = 10;
                }else{
                        device["isOn"] = true;
                        device["centertext"]  = 25;
                }
                deviceList[i] = device;
            }
        }else if(sceneName == "观影模式"){
            for(int i = 0; i < deviceList.size(); ++i)
            {
                QVariantMap device = deviceList[i].toMap();
                if(device["type"] == "SliderCard")
                {
                        device["isOn"] = true;
                        device["centertext"] = 20;
                }else{
                        device["isOn"] = true;
                        device["centertext"]  = 26;
                }
                deviceList[i] = device;
            }
        }else if(sceneName == "睡眠模式"){
            for(int i = 0; i < deviceList.size(); ++i)
            {
                QVariantMap device = deviceList[i].toMap();
                if(device["type"] == "SliderCard")
                {
                        device["isOn"] = false;
                        device["centertext"] = 50;
                }else{
                        // 按键设备
                    if(device["name"] == "空调")
                    {
                            device["isOn"] = true;
                            device["centertext"] = 25;
                    }else{
                        device["isOn"] = false;
                        device["centertext"] = 27;
                    }
                }
                deviceList[i] = device;
            }
        }
        //qDebug() << "deviceList:" << deviceList;
        // 设置设备列表
        m_roomData[roomName]["deviceList"] = deviceList;
        
        // 保存设备状态到数据库
        m_sqlConnect.saveDeviceList(roomName, deviceList);
        
        //qDebug() << "m_roomData[roomName][\"deviceList\"]:" << m_roomData[roomName]["deviceList"];
        // 发送信号
        //if (roomName == "livingroom") emit livingroomDataChanged();
    }
}


/* void GlobalDataManager::mqttsetRoomData(QString roomName, QString deviceId, bool state, int value)
{
    if(m_roomData.contains(roomName))
    {
        // 获取设备列表
        QVariantList deviceList = m_roomData[roomName]["deviceList"].toList();
        for(int i = 0; i < deviceList.size(); ++i)
        {
            QVariantMap device = deviceList[i].toMap();
            if(device["id"] == deviceId)
            {
                device["isOn"] = state;
                device["centertext"] = value;
                deviceList[i] = device;
                break;
            }
        }
        // 设置设备列表
        m_roomData[roomName]["deviceList"] = deviceList;
        // 发送信号
        if (roomName == "livingroom") emit livingroomDataChanged(roomName,state,deviceId,value);
        else if (roomName == "bedroom") emit bedroomDataChanged(roomName,state,deviceId,value);
        else if (roomName == "kitchen") emit kitchenDataChanged(roomName,state,deviceId,value);
        else if (roomName == "bathroom") emit bathroomDataChanged(roomName,state,deviceId,value);
        else if (roomName == "study") emit studyDataChanged(roomName,state,deviceId,value);
    }
} */
