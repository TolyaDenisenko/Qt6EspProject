/****************************************************************************
** Meta object code from reading C++ file 'esp32controller.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../esp32controller.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'esp32controller.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN15ESP32ControllerE_t {};
} // unnamed namespace

template <> constexpr inline auto ESP32Controller::qt_create_metaobjectdata<qt_meta_tag_ZN15ESP32ControllerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ESP32Controller",
        "connectedChanged",
        "",
        "relayChanged",
        "relay_2Changed",
        "relay_3Changed",
        "relay_4Changed",
        "servo1Changed",
        "servo2Changed",
        "imuDataChanged",
        "setRelay",
        "state",
        "setRelay_2",
        "setRelay_3",
        "setRelay_4",
        "setServo1",
        "angle",
        "setServo2",
        "resetAll",
        "connectToEsp32",
        "ip",
        "onConnected",
        "onDisconnected",
        "onTextMessageReceived",
        "message",
        "connected",
        "relay",
        "relay_2",
        "relay_3",
        "relay_4",
        "servo1",
        "servo2",
        "gyroX",
        "gyroY",
        "gyroZ",
        "accelX",
        "accelY",
        "accelZ",
        "temperature"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'connectedChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'relayChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'relay_2Changed'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'relay_3Changed'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'relay_4Changed'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'servo1Changed'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'servo2Changed'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'imuDataChanged'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setRelay'
        QtMocHelpers::SlotData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Slot 'setRelay_2'
        QtMocHelpers::SlotData<void(bool)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Slot 'setRelay_3'
        QtMocHelpers::SlotData<void(bool)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Slot 'setRelay_4'
        QtMocHelpers::SlotData<void(bool)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Slot 'setServo1'
        QtMocHelpers::SlotData<void(int)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 },
        }}),
        // Slot 'setServo2'
        QtMocHelpers::SlotData<void(int)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 },
        }}),
        // Slot 'resetAll'
        QtMocHelpers::SlotData<void()>(18, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'connectToEsp32'
        QtMocHelpers::SlotData<void(const QString &)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 20 },
        }}),
        // Slot 'connectToEsp32'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void),
        // Slot 'onConnected'
        QtMocHelpers::SlotData<void()>(21, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDisconnected'
        QtMocHelpers::SlotData<void()>(22, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onTextMessageReceived'
        QtMocHelpers::SlotData<void(const QString &)>(23, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 24 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'connected'
        QtMocHelpers::PropertyData<bool>(25, QMetaType::Bool, QMC::DefaultPropertyFlags, 0),
        // property 'relay'
        QtMocHelpers::PropertyData<bool>(26, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'relay_2'
        QtMocHelpers::PropertyData<bool>(27, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'relay_3'
        QtMocHelpers::PropertyData<bool>(28, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 3),
        // property 'relay_4'
        QtMocHelpers::PropertyData<bool>(29, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 4),
        // property 'servo1'
        QtMocHelpers::PropertyData<int>(30, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 5),
        // property 'servo2'
        QtMocHelpers::PropertyData<int>(31, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 6),
        // property 'gyroX'
        QtMocHelpers::PropertyData<float>(32, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
        // property 'gyroY'
        QtMocHelpers::PropertyData<float>(33, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
        // property 'gyroZ'
        QtMocHelpers::PropertyData<float>(34, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
        // property 'accelX'
        QtMocHelpers::PropertyData<float>(35, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
        // property 'accelY'
        QtMocHelpers::PropertyData<float>(36, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
        // property 'accelZ'
        QtMocHelpers::PropertyData<float>(37, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
        // property 'temperature'
        QtMocHelpers::PropertyData<float>(38, QMetaType::Float, QMC::DefaultPropertyFlags, 7),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ESP32Controller, qt_meta_tag_ZN15ESP32ControllerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ESP32Controller::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15ESP32ControllerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15ESP32ControllerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15ESP32ControllerE_t>.metaTypes,
    nullptr
} };

void ESP32Controller::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ESP32Controller *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->connectedChanged(); break;
        case 1: _t->relayChanged(); break;
        case 2: _t->relay_2Changed(); break;
        case 3: _t->relay_3Changed(); break;
        case 4: _t->relay_4Changed(); break;
        case 5: _t->servo1Changed(); break;
        case 6: _t->servo2Changed(); break;
        case 7: _t->imuDataChanged(); break;
        case 8: _t->setRelay((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 9: _t->setRelay_2((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->setRelay_3((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->setRelay_4((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 12: _t->setServo1((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 13: _t->setServo2((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 14: _t->resetAll(); break;
        case 15: _t->connectToEsp32((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 16: _t->connectToEsp32(); break;
        case 17: _t->onConnected(); break;
        case 18: _t->onDisconnected(); break;
        case 19: _t->onTextMessageReceived((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::connectedChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::relayChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::relay_2Changed, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::relay_3Changed, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::relay_4Changed, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::servo1Changed, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::servo2Changed, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (ESP32Controller::*)()>(_a, &ESP32Controller::imuDataChanged, 7))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->isConnected(); break;
        case 1: *reinterpret_cast<bool*>(_v) = _t->relay(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->relay_2(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->relay_3(); break;
        case 4: *reinterpret_cast<bool*>(_v) = _t->relay_4(); break;
        case 5: *reinterpret_cast<int*>(_v) = _t->servo1(); break;
        case 6: *reinterpret_cast<int*>(_v) = _t->servo2(); break;
        case 7: *reinterpret_cast<float*>(_v) = _t->gyroX(); break;
        case 8: *reinterpret_cast<float*>(_v) = _t->gyroY(); break;
        case 9: *reinterpret_cast<float*>(_v) = _t->gyroZ(); break;
        case 10: *reinterpret_cast<float*>(_v) = _t->accelX(); break;
        case 11: *reinterpret_cast<float*>(_v) = _t->accelY(); break;
        case 12: *reinterpret_cast<float*>(_v) = _t->accelZ(); break;
        case 13: *reinterpret_cast<float*>(_v) = _t->temperature(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 1: _t->setRelay(*reinterpret_cast<bool*>(_v)); break;
        case 2: _t->setRelay_2(*reinterpret_cast<bool*>(_v)); break;
        case 3: _t->setRelay_3(*reinterpret_cast<bool*>(_v)); break;
        case 4: _t->setRelay_4(*reinterpret_cast<bool*>(_v)); break;
        case 5: _t->setServo1(*reinterpret_cast<int*>(_v)); break;
        case 6: _t->setServo2(*reinterpret_cast<int*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *ESP32Controller::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ESP32Controller::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15ESP32ControllerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ESP32Controller::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 20)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 20;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 20)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 20;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 14;
    }
    return _id;
}

// SIGNAL 0
void ESP32Controller::connectedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void ESP32Controller::relayChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void ESP32Controller::relay_2Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void ESP32Controller::relay_3Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void ESP32Controller::relay_4Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void ESP32Controller::servo1Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void ESP32Controller::servo2Changed()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void ESP32Controller::imuDataChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}
QT_WARNING_POP
