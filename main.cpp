#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QLoggingCategory>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtMultimedia/QtMultimedia>
#include <QDebug>
#include <QFont>
#include <QScreen>
#include <QDateTime>
#include <QTimer>
#include <QPixmap>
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

    /*
    // 等待界面完全加载并渲染完成后截图（延迟1秒）
    QTimer::singleShot(1000, &app, [&app]() {
        QScreen *screen = app.primaryScreen();
        if (screen) {
            QPixmap screenshot = screen->grabWindow(0);
            if (!screenshot.isNull()) {
                // 保存截图，文件名带时间戳
                QString fileName = QString("screenshot_%1.png")
                                   .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));
                if (screenshot.save(fileName, "PNG")) {
                    qDebug() << "Initial screenshot saved:" << fileName;
                } else {
                    qWarning() << "Failed to save screenshot";
                }
            } else {
                qWarning() << "Failed to grab screenshot";
            }
        } else {
            qWarning() << "No screen available";
        }
    });
    */
    return app.exec();
}
