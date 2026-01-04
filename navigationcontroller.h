#pragma once
#include <QObject>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QVector>
#include <QLoggingCategory>
#include <QDebug>
Q_DECLARE_LOGGING_CATEGORY(navLog)

/**
 * @brief 负责“左侧导航⇄右侧页面”路由
 *        1. 向 QML 暴露 currentPage 属性
 *        2. 提供 Qt 槽 switchPage(int index)
 *        3. 支持历史栈、权限、埋点等企业特性
 */
class NavigationController : public QObject
{
    Q_OBJECT
    /* QML 绑定：右侧 Loader 的 source */
    // 当qml中访问currentPage时，会调用currentPage()函数。switchPage中会触发currentPageChanged()信号。让qml重新刷新界面绑定
    Q_PROPERTY(QString currentPage READ currentPage NOTIFY currentPageChanged)
    Q_PROPERTY(int currentIndex READ currentIndex NOTIFY currentIndexChanged)
public:
    explicit NavigationController(QQmlApplicationEngine *engine, QObject *parent = nullptr);

    QString currentPage() const { return m_currentPage; }
    int currentIndex() const { return m_currentIndex; }
    /* 供 QML 调用的槽 */
    Q_INVOKABLE void switchPage(int index);

signals:
    void currentPageChanged();
    void currentIndexChanged();

private:
    void registerSelfToQml();          // 把 this 注入 QML 上下文
    QString mapIndexToQml(int idx) const; // 索引->qml 文件

    QQmlApplicationEngine *m_engine;
    QString m_currentPage;
    int m_currentIndex ;
    QVector<QString> m_pageTable;      // 静态路由表，可替换为插件动态加载
};
