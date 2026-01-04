#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QLoggingCategory>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtMultimedia/QtMultimedia>
#include <QDebug>
#include <QFont>
#include <QCameraInfo>
#include "navigationcontroller.h"
#include "GlobalDataManager.h"
#include "WeatherHelper.h"
#include "DeviceControl.h"
#include "mqttconnection.h"

Q_LOGGING_CATEGORY(mainLog, "main")

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;
    
    QFont defaultFont  = QGuiApplication::font();
    qDebug() << "Default font family:" << defaultFont.family();
    qDebug() << "Default font point size:" << defaultFont.pointSize();
    qDebug() << "Default font pixel size:" << defaultFont.pixelSize();

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [](QObject *obj, const QUrl &objUrl) {
        if (!obj) {
            qCCritical(mainLog) << "Failed to load QML:" << objUrl;
            QCoreApplication::exit(-1);
        }
    }, Qt::QueuedConnection);

    qmlRegisterSingletonType<GlobalDataManager>("App", 1, 0, "GlobalData", 
    [](QQmlEngine *engine, QJSEngine *scriptEngine) -> QObject * {
        Q_UNUSED(engine)
        Q_UNUSED(scriptEngine)
        return GlobalDataManager::instance();
    });
    
    qmlRegisterSingletonType<WeatherHelper>("App", 1, 0, "WeatherHelper", 
    [](QQmlEngine *engine, QJSEngine *scriptEngine) -> QObject * {
        Q_UNUSED(engine)
        Q_UNUSED(scriptEngine)
        return WeatherHelper::instance();
    });

    /* 3. 控制器必须构造在 engine.load 之前，保证 QML 侧能拿到 nav 对象 */
    NavigationController nav(&engine);
    // 设备控制类
    DeviceControl deviceControl;
    // mqtt连接类
    MqttConnection mqttConnection;


    const QUrl url(QStringLiteral("qrc:/main.qml"));
    engine.load(url);

    return app.exec();
}
