/****************************************************************************
** Meta object code from reading C++ file 'gamehelpwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../gui/desktop/gamehelpwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gamehelpwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_GameHelpWindow_t {
    QByteArrayData data[10];
    char stringdata0[131];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_GameHelpWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_GameHelpWindow_t qt_meta_stringdata_GameHelpWindow = {
    {
QT_MOC_LITERAL(0, 0, 14), // "GameHelpWindow"
QT_MOC_LITERAL(1, 15, 19), // "chengetextslotScore"
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 8), // "newScore"
QT_MOC_LITERAL(4, 45, 23), // "chengetextslotHighScore"
QT_MOC_LITERAL(5, 69, 12), // "newScorehigh"
QT_MOC_LITERAL(6, 82, 11), // "updateScore"
QT_MOC_LITERAL(7, 94, 11), // "updateLevel"
QT_MOC_LITERAL(8, 106, 8), // "newLevel"
QT_MOC_LITERAL(9, 115, 15) // "updateNextPiece"

    },
    "GameHelpWindow\0chengetextslotScore\0\0"
    "newScore\0chengetextslotHighScore\0"
    "newScorehigh\0updateScore\0updateLevel\0"
    "newLevel\0updateNextPiece"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_GameHelpWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   39,    2, 0x0a /* Public */,
       4,    1,   42,    2, 0x0a /* Public */,
       6,    1,   45,    2, 0x0a /* Public */,
       7,    1,   48,    2, 0x0a /* Public */,
       9,    0,   51,    2, 0x0a /* Public */,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    5,
    QMetaType::Void, QMetaType::Int,    3,
    QMetaType::Void, QMetaType::Int,    8,
    QMetaType::Void,

       0        // eod
};

void GameHelpWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<GameHelpWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->chengetextslotScore((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->chengetextslotHighScore((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->updateScore((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->updateLevel((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->updateNextPiece(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject GameHelpWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_GameHelpWindow.data,
    qt_meta_data_GameHelpWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *GameHelpWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GameHelpWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_GameHelpWindow.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int GameHelpWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
