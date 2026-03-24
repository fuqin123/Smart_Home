#include <sqlconnect.h>

// 初始化sqlite数据库连接
SqlConnect::SqlConnect()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("Smart_Home.db");
        if (!db.open()) {
            qDebug() << "Error opening database";
        } else {
            qDebug() << "Database opened successfully";
            //qDebug() << "Database file path:" << db.databaseName();
        }

    // 创建对应的sql对象
    

}

