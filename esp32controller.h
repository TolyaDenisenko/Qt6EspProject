#ifndef ESP32CONTROLLER_H
#define ESP32CONTROLLER_H

#include <QObject>
#include <QtWebSockets/QWebSocket>

class ESP32Controller : public QObject {
    Q_OBJECT // <--- ОБЯЗАТЕЛЬНО! Без этого QML не увидит класс

public:
    explicit ESP32Controller(QObject *parent = nullptr);

    // ===== СВОЙСТВА (QML видит эти имена) =====

    // 1. Статус подключения
    // READ = isConnected (геттер)
    Q_PROPERTY(bool connected READ isConnected NOTIFY connectedChanged)
    bool isConnected() const { return m_connected; } // <-- Геттер называется isConnected

    // 2. Реле
    Q_PROPERTY(bool relay READ relay WRITE setRelay NOTIFY relayChanged)
    bool relay() const { return m_relay; }

    Q_PROPERTY(bool relay_2 READ relay_2 WRITE setRelay_2 NOTIFY relay_2Changed)
    bool relay_2() const { return m_relay_2; }

    Q_PROPERTY(bool relay_3 READ relay_3 WRITE setRelay_3 NOTIFY relay_3Changed)
    bool relay_3() const { return m_relay_3; }

    Q_PROPERTY(bool relay_4 READ relay_4 WRITE setRelay_4 NOTIFY relay_4Changed)
    bool relay_4() const { return m_relay_4; }


   // Q_PROPERTY(bool name READ name WRITE setName NOTIFY nameChanged FINAL)

    // 3. Серво 1
    Q_PROPERTY(int servo1 READ servo1 WRITE setServo1 NOTIFY servo1Changed)
    int servo1() const { return m_servo1; }

    // 4. Серво 2
    Q_PROPERTY(int servo2 READ servo2 WRITE setServo2 NOTIFY servo2Changed)
    int servo2() const { return m_servo2; }

    // 5. IMU (Данные гироскопа)
    Q_PROPERTY(float gyroX READ gyroX NOTIFY imuDataChanged)
    float gyroX() const { return m_gyroX; }

    Q_PROPERTY(float gyroY READ gyroY NOTIFY imuDataChanged)
    float gyroY() const { return m_gyroY; }

    Q_PROPERTY(float gyroZ READ gyroZ NOTIFY imuDataChanged)
    float gyroZ() const { return m_gyroZ; }

    Q_PROPERTY(float accelX READ accelX NOTIFY imuDataChanged)
    float accelX() const { return m_accelX; }

    Q_PROPERTY(float accelY READ accelY NOTIFY imuDataChanged)
    float accelY() const { return m_accelY; }

    Q_PROPERTY(float accelZ READ accelZ NOTIFY imuDataChanged)
    float accelZ() const { return m_accelZ; }

    Q_PROPERTY(float temperature READ temperature NOTIFY imuDataChanged)
    float temperature() const { return m_temperature; }


public slots:
    // Функции, которые мы вызываем из QML
    void setRelay(bool state);
    void setRelay_2(bool state);
    void setRelay_3(bool state);
    void setRelay_4(bool state);
    void setServo1(int angle);
    void setServo2(int angle);
    void resetAll();
    void connectToEsp32(const QString& ip = "192.168.4.1");

signals:
    // Сигналы об изменении
    void connectedChanged();
    void relayChanged();
    void relay_2Changed();
    void relay_3Changed();
    void relay_4Changed();
    void servo1Changed();
    void servo2Changed();
    void imuDataChanged();

private slots:
    // Внутренние обработчики (скрыты от QML)
    void onConnected();     // <-- Это слот события, НЕ геттер
    void onDisconnected();
    void onTextMessageReceived(const QString& message);

private:
    void sendCommand(const QString& cmd);
    void parseJson(const QString& json);

    QWebSocket *m_socket = nullptr;

    // Переменные состояния
    bool m_connected = false;
    bool m_relay = false;
    bool m_relay_2 = false;
    bool m_relay_3 = false;
    bool m_relay_4 = false;
    int m_servo1 = 90;
    int m_servo2 = 90;

    // Переменные IMU
    float m_gyroX = 0, m_gyroY = 0, m_gyroZ = 0;
    float m_accelX = 0, m_accelY = 0, m_accelZ = 0;
    float m_temperature = 0;
};

#endif // ESP32CONTROLLER_H


// class ESP32Controller:public QObject
// {
//     Q_OBJECT
//     //Свойства для привязки в QML

//     Q_PROPERTY(bool relay READ relay WRITE setRelay NOTIFY relayChanged)
//     Q_PROPERTY(int servo1 READ servo1 WRITE setServo1 NOTIFY servo1Changed)
//     Q_PROPERTY(int servo2 READ servo2 WRITE setServo2 NOTIFY servo2Changed)
//     Q_PROPERTY(bool connected READ isConnected NOTIFY connectedChanged)


// public:
//    explicit ESP32Controller(QObject *parent = nullptr);

//     bool relay()const{return m_relay;}
//    int servo1()const{return m_servo1;}
//     int servo2()const{return m_servo2;}
//    bool isConnected()const{return m_connected;}

// public slots:
//    void setRelay(bool state);
//     void setServo1(int angle);
//    void setServo2(int angle);
//     void resetAll();
//    void connectToEsp32(const QString& ip = "192.168.4.1");

// signals:
//    void relayChanged();
//     void servo1Changed();
//    void servo2Changed();
//     void connectedChanged();

//    private slots:
//     void onConnected();
//        void onDisconnected();
//     void onTextMessageReceived(const QString& message);

//    private:
//     void sendCommand(const QString& cmd);
//        void parseJson(const QString& json);

//     QWebSocket *m_socket;
//        bool m_connected = false;
//     bool m_relay = false;
//        int m_servo1 = 90;
//     int m_servo2 = 90;




// };

// #endif // ESP32CONTROLLER_H
