#include "navigationcontroller.h"
#include <QQmlContext>

Q_LOGGING_CATEGORY(navLog, "nav.controller")

NavigationController::NavigationController(QQmlApplicationEngine *engine, QObject *parent)
    : QObject(parent), m_engine(engine)
{
    // 初始化导航路由表
    m_pageTable = {
        QStringLiteral("qrc:/livingroom.qml"), // 0 客厅
        QStringLiteral("qrc:/bedroom.qml"),    // 1 主卧
        QStringLiteral("qrc:/kitchen.qml"),    // 2 厨房
        QStringLiteral("qrc:/bathroom.qml"),        // 3 浴室
        QStringLiteral("qrc:/study.qml"),           // 4 书房
        QStringLiteral("qrc:/energy.qml"),          // 5 能源统计
        QStringLiteral("qrc:/monitoring.qml"),      // 6 自动化
        QStringLiteral("qrc:/setting.qml")         // 7 系统设置
    };

    registerSelfToQml();
    /* 默认页 */
    switchPage(0);
}

// 挂载函数：把 this 挂到 QML 的 nav 对象
void NavigationController::registerSelfToQml()
{
    // 把 this 挂到 QML 的 nav 对象
    m_engine->rootContext()->setContextProperty("nav", this);
}

void NavigationController::switchPage(int index)
{
    if (index < 0 || index >= m_pageTable.size()) {
        qCWarning(navLog) << "Invalid page index" << index;
        return;
    }

    const QString qmlFile = mapIndexToQml(index);
    //qDebug() << "currentIndex" << currentIndex;
    if (qmlFile == m_currentPage)
    {
        return; // 避免重复加载
    }
    if (m_currentIndex != index) {
        m_currentIndex = index;
        emit currentIndexChanged();
        //qDebug() << "currentIndexChanged" << m_currentIndex;
    }
   //qCInfo(navLog) << "Switch to" << qmlFile;
    m_currentPage = qmlFile;
    emit currentPageChanged();
}

QString NavigationController::mapIndexToQml(int idx) const
{
    return m_pageTable.at(idx);
}
