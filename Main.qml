import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts
import ESP32Control 1.0

ApplicationWindow {
    id: window
    width: 500
    height: 750
    visible: true
    title: "ESP32 Control (2 Servos + IMU)"
    Material.theme: Material.Dark
    Material.accent: Material.LightGreen
    // Наш C++ контроллер
    ESP32Controller {
        id: esp32
        Component.onCompleted: esp32.connectToEsp32("192.168.4.1")
    }


    ScrollView {
        anchors.fill: parent
        //anchors.centerIn: parent
        ScrollBar.vertical.policy: ScrollBar.AsNeeded


        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 5
            spacing: 15


                // === 1. Статус подключения ===
                Text {
                    text: esp32.connected ? " Подключено" : "🔴 Отключено"
                    color: esp32.connected ? "green" : "red"
                    font.bold: true
                    font.pixelSize: 18
                }

                // === 2. РЕЛЕ (Опционально) ===
                GroupBox {

                    title: "🔌 Реле"
                    Layout.fillWidth: true


                GridLayout{

                    columns: 2
                    columnSpacing: 5
                    rowSpacing: 5

                    //row1
                    Switch {
                        text: "Реле кухня"
                        checked: esp32.relay
                        onCheckedChanged: esp32.relay = checked
                    }

                    Switch {
                        text:"Реле комната"
                        checked: esp32.relay_2
                        onCheckedChanged: esp32.relay_2 = checked
                    }

                    Switch {
                        text:"Реле ванная"
                        checked: esp32.relay_3
                        onCheckedChanged: esp32.relay_3 = checked
                    }

                    //row2
                    Switch {
                        text:"Реле гараж"
                        checked: esp32.relay_4
                        onCheckedChanged: esp32.relay_4 = checked
                    }

                }

                }

                // === 3. СЕРВОПРИВОД 1 (Главное!) ===
                GroupBox {
                    title: "🎚️ Servo 1"
                    Layout.fillWidth: true


                    RowLayout {

                        Label {
                            text: "Угол:"
                            width: 50
                        }

                        Slider {
                            id: slider1
                            from: 0
                            to: 1023
                            value: esp32.servo1

                            // 🔴 ВАЖНО: Отправляем команду ТОЛЬКО при отпускании
                            // Это предотвращает сброс на 0 и мерцание
                            onPressedChanged: {
                                if (!pressed) {
                                    esp32.setServo1(value);
                                }
                            }

                            Layout.fillWidth: true
                        }

                        Label {
                            text: slider1.value.toFixed(0) + "°"
                            font.bold: true
                            width: 50
                            horizontalAlignment: Text.AlignRight
                        }
                    }
                }

                // === 4. СЕРВОПРИВОД 2 (Главное!) ===
                GroupBox {
                    title: "🎚️ Servo 2"
                    Layout.fillWidth: true

                    RowLayout {
                        Label {
                            text: "Угол:"
                            width: 50
                        }

                        Slider {
                            id: slider2
                            from: 0
                            to: 1023
                            value: esp32.servo2

                            // 🔴 ВАЖНО: Отправляем команду ТОЛЬКО при отпускании
                            onPressedChanged: {
                                if (!pressed) {
                                    esp32.setServo2(value);
                                }
                            }

                            Layout.fillWidth: true
                        }

                        Label {
                            text: slider2.value.toFixed(0) + "°"
                            font.bold: true
                            width: 50
                            horizontalAlignment: Text.AlignRight
                        }
                    }
                }

                // 🔴 НОВЫЕ: Данные гироскопа
                GroupBox {
                    title: " Гироскоп (deg/s)"
                    Layout.fillWidth: true


                    ColumnLayout {

                        RowLayout {

                            Label {
                                text: "X:"
                                width: 30
                            }
                            ProgressBar {
                                value: esp32.gyroX + 250  // Смещение для отображения -250..+250
                                from: 0
                                to: 500
                                Layout.fillWidth: true
                            }
                            Label {
                                text: esp32.gyroX.toFixed(1)
                                font.bold: true
                                width: 60
                            }
                        }

                        RowLayout {
                            Label {
                                text: "Y:"
                                width: 30
                            }
                            ProgressBar {
                                value: esp32.gyroY + 250
                                from: 0
                                to: 500
                                Layout.fillWidth: true
                            }
                            Label {
                                text: esp32.gyroY.toFixed(1)
                                font.bold: true
                                width: 60
                            }
                        }

                        RowLayout {
                            Label {
                                text: "Z:"
                                width: 30
                            }
                            ProgressBar {
                                value: esp32.gyroZ + 250
                                from: 0
                                to: 500
                                Layout.fillWidth: true
                            }
                            Label {
                                text: esp32.gyroZ.toFixed(1)
                                font.bold: true
                                width: 60
                            }
                        }
                    }
                }

                // 🔴 Акселерометр
                GroupBox {
                    title: "📐 Акселерометр (g)"
                    // Layout.fillWidth: true
                    Layout.fillWidth: true

                    ColumnLayout {
                        RowLayout {
                            Label {
                                text: "X:"
                                width: 30
                            }
                            ProgressBar {
                                value: esp32.accelX + 2
                                from: 0
                                to: 4
                                Layout.fillWidth: true
                            }
                            Label {
                                text: esp32.accelX.toFixed(2)
                                font.bold: true
                                width: 60
                            }
                        }
                        RowLayout {
                            Label {
                                text: "Y:"
                                width: 30
                            }
                            ProgressBar {
                                value: esp32.accelY + 2
                                from: 0
                                to: 4
                                Layout.fillWidth: true
                            }
                            Label {
                                text: esp32.accelY.toFixed(2)
                                font.bold: true
                                width: 60
                            }
                        }
                        RowLayout {
                            Label {
                                text: "Z:"
                                width: 30
                            }
                            ProgressBar {
                                value: esp32.accelZ + 2
                                from: 0
                                to: 4
                                Layout.fillWidth: true
                            }
                            Label {
                                text: esp32.accelZ.toFixed(2)
                                font.bold: true
                                width: 60
                            }
                        }
                    }
                }

                // Температура
                GroupBox {
                    title: "🌡️ Температура"
                    Layout.fillWidth: true
                    Label {
                        text: "ICM-20948: " + esp32.temperature.toFixed(1) + " °C"
                        font.pixelSize: 14
                    }
                }

                // === 6. Кнопка сброса ===
                Button {
                    text: "🔄 RESET ALL"
                    Layout.fillWidth: true
                    onClicked: esp32.resetAll()
                }
            }

    }
}
