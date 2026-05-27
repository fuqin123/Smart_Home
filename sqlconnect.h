#ifndef SQLCONNECT_H
#define SQLCONNECT_H
#include <QApplication>
#include <QSqlDatabase>
#include <qdebug.h>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QMap>
#include <QString>

class SqlConnect
{
public:
    SqlConnect();
    
    // 保存房间设备状态到数据库
    void saveDeviceList(const QString& roomName, const QVariantList& deviceList);
    
    // 从数据库读取房间设备状态
    QVariantList loadDeviceList(const QString& roomName);
    
    // 初始化数据库表结构
    void initDatabase();
    
private:
    QSqlDatabase m_db;
};


#endif // SQLCONNECT_H
