#include "esp32controller.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>

ESP32Controller::ESP32Controller(QObject *parent)
    : QObject(parent) {

    // Создаем сокет с задержкой, чтобы объект полностью инициализировался
    QTimer::singleShot(0, this, [this]() {
        m_socket = new QWebSocket(QString(), QWebSocketProtocol::VersionLatest, this);
        if (!m_socket) return;

        // Подключаем сигналы сокета к нашим СЛОТАМ
        connect(m_socket, &QWebSocket::connected, this, &ESP32Controller::onConnected);
        connect(m_socket, &QWebSocket::disconnected, this, &ESP32Controller::onDisconnected);
        connect(m_socket, &QWebSocket::textMessageReceived, this, &ESP32Controller::onTextMessageReceived);
    });
}

void ESP32Controller::connectToEsp32(const QString& ip) {
    if (!m_socket) {
        QTimer::singleShot(500, this, [this, ip]() { connectToEsp32(ip); });
        return;
    }
    qDebug() << "Connecting to ws://" << ip << ":81";
    m_socket->open(QUrl(QString("ws://%1:81").arg(ip)));
}

// === ОБРАБОТЧИКИ СОБЫТИЙ (Private Slots) ===

void ESP32Controller::onConnected() {
    m_connected = true;
    emit connectedChanged(); // Оповещаем QML, что статус изменился
    qDebug() << "✅ Connected to ESP32";
}

void ESP32Controller::onDisconnected() {
    m_connected = false;
    emit connectedChanged();
    qDebug() << "❌ Disconnected";

    // Попытка переподключения через 3 сек
    QTimer::singleShot(3000, this, [this]() {
        if (!m_connected && m_socket) connectToEsp32("192.168.4.1");
    });
}

void ESP32Controller::onTextMessageReceived(const QString& message) {
    if (!message.isEmpty()) parseJson(message);
}

// === УПРАВЛЕНИЕ (Public Slots) ===

void ESP32Controller::setRelay(bool state) {
    if (m_relay != state) {
        m_relay = state;
        sendCommand(QString("RELAY:%1").arg(state ? 1 : 0));
        emit relayChanged();
    }
}

void ESP32Controller::setRelay_2(bool state){
    if(m_relay_2 != state){
        m_relay_2 = state;
        sendCommand(QString("RELAY2:%1").arg(state ? 1:0));
        emit relay_2Changed();
    }
}

void ESP32Controller::setRelay_3(bool state){
    if(m_relay_3 != state){
        m_relay_3 = state;
        sendCommand(QString("RELAY2:%1").arg(state ? 1:0));
        emit relay_3Changed();
    }
}

void ESP32Controller::setRelay_4(bool state){
    if(m_relay_4 != state){
        m_relay_4 = state;
        sendCommand(QString("RELAY2:%1").arg(state ? 1:0));
        emit relay_4Changed();
    }
}

void ESP32Controller::setServo1(int angle) {
    angle = qBound(0, angle, 1023);
    if (m_servo1 != angle) {
        m_servo1 = angle;
        sendCommand(QString("S1:%1").arg(angle));
        emit servo1Changed();
    }
}

void ESP32Controller::setServo2(int angle) {
    angle = qBound(0, angle, 1023);
    if (m_servo2 != angle) {
        m_servo2 = angle;
        sendCommand(QString("S2:%1").arg(angle));
        emit servo2Changed();
    }
}

void ESP32Controller::resetAll() {
    sendCommand("RESET");
}

// === ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ===

void ESP32Controller::sendCommand(const QString& cmd) {
    if (m_socket && m_connected && m_socket->isValid()) {
        m_socket->sendTextMessage(cmd);
    }
}

void ESP32Controller::parseJson(const QString& json) {
    QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8());
    if (!doc.isObject()) return;

    QJsonObject obj = doc.object();

    // Обновляем переменные и эмитим сигналы
    if (obj.contains("relay")) {
        bool val = obj["relay"].toInt() != 0;
        if (m_relay != val) { m_relay = val; emit relayChanged(); }
    }

    if (obj.contains("s1")) {
        int val = obj["s1"].toInt();
        if (m_servo1 != val) { m_servo1 = val; emit servo1Changed(); }
    }

    if (obj.contains("s2")) {
        int val = obj["s2"].toInt();
        if (m_servo2 != val) { m_servo2 = val; emit servo2Changed(); }
    }

    // IMU
    if (obj.contains("gx")) m_gyroX = obj["gx"].toDouble();
    if (obj.contains("gy")) m_gyroY = obj["gy"].toDouble();
    if (obj.contains("gz")) m_gyroZ = obj["gz"].toDouble();
    if (obj.contains("ax")) m_accelX = obj["ax"].toDouble();
    if (obj.contains("ay")) m_accelY = obj["ay"].toDouble();
    if (obj.contains("az")) m_accelZ = obj["az"].toDouble();
    if (obj.contains("temp")) m_temperature = obj["temp"].toDouble();

    emit imuDataChanged();
}