#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml>
#include "esp32controller.h"



int main(int argc, char *argv[])
{
    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    qmlRegisterType<ESP32Controller>("ESP32Control", 1,0,"ESP32Controller");
    // engine.load(QUrl(QStringLiteral("main.qml")));


    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
   //  engine.load(QUrl(QStringLiteral("main.qml")));
   // engine.loadFromModule("mobileEsp", "Main");
    engine.loadFromModule("mobileEsp", "Main");
    return QCoreApplication::exec();
}
