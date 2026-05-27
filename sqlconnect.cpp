#include "sqlconnect.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

// 初始化sqlite数据库连接
SqlConnect::SqlConnect()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("Smart_Home.db");
    if (!m_db.open()) {
        qDebug() << "Error opening database:" << m_db.lastError().text();
    } else {
        qDebug() << "Database opened successfully";
        // 初始化数据库表结构
        initDatabase();
    }
}

// 初始化数据库表结构
void SqlConnect::initDatabase()
{
    QSqlQuery query;
    
    // 创建设备状态表
    QString createTableSQL = R"(
        CREATE TABLE IF NOT EXISTS device_states (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            room_name TEXT NOT NULL,
            device_id TEXT NOT NULL,
            is_on INTEGER NOT NULL,
            centertext INTEGER NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
            UNIQUE(room_name, device_id)
        )
    )";
    
    if (!query.exec(createTableSQL)) {
        qDebug() << "Failed to create table:" << query.lastError().text();
    } else {
        qDebug() << "Device states table initialized successfully";
    }
}

// 保存房间设备状态到数据库
void SqlConnect::saveDeviceList(const QString& roomName, const QVariantList& deviceList)
{
    if (!m_db.isOpen()) {
        qDebug() << "Database is not open";
        return;
    }
    
    QSqlQuery query;
    
    // 使用事务提高性能
    m_db.transaction();
    
    for (const QVariant& deviceVariant : deviceList) {
        QVariantMap device = deviceVariant.toMap();
        
        QString deviceId = device["deviceId"].toString();
        bool isOn = device["isOn"].toBool();
        int centertext = device["centertext"].toInt();
        
        // 使用INSERT OR REPLACE来更新或插入数据
        QString sql = "INSERT OR REPLACE INTO device_states "
                     "(room_name, device_id, is_on, centertext, timestamp) "
                     "VALUES (:room_name, :device_id, :is_on, :centertext, CURRENT_TIMESTAMP)";
        
        query.prepare(sql);
        query.bindValue(":room_name", roomName);
        query.bindValue(":device_id", deviceId);
        query.bindValue(":is_on", isOn ? 1 : 0);
        query.bindValue(":centertext", centertext);
        
        if (!query.exec()) {
            qDebug() << "Failed to save device state:" << query.lastError().text()
                     << "Room:" << roomName << "Device:" << deviceId;
        }
    }
    
    if (!m_db.commit()) {
        qDebug() << "Failed to commit transaction:" << m_db.lastError().text();
        m_db.rollback();
    } else {
        qDebug() << "Device states saved successfully for room:" << roomName;
    }
}

// 从数据库读取房间设备状态
QVariantList SqlConnect::loadDeviceList(const QString& roomName)
{
    QVariantList result;
    
    if (!m_db.isOpen()) {
        qDebug() << "Database is not open";
        return result;
    }
    
    QSqlQuery query;
    QString sql = "SELECT device_id, is_on, centertext FROM device_states WHERE room_name = :room_name";
    query.prepare(sql);
    query.bindValue(":room_name", roomName);
    
    if (!query.exec()) {
        qDebug() << "Failed to load device states:" << query.lastError().text();
        return result;
    }
    
    // 将查询结果转换为QVariantList
    while (query.next()) {
        QVariantMap deviceState;
        deviceState["deviceId"] = query.value(0).toString();
        deviceState["isOn"] = query.value(1).toBool();
        deviceState["centertext"] = query.value(2).toInt();
        result.append(deviceState);
    }
    
    qDebug() << "Loaded" << result.size() << "device states for room:" << roomName;
    return result;
}

