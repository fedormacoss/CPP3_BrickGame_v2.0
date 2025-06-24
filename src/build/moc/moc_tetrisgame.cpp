/****************************************************************************
** Meta object code from reading C++ file 'tetrisgame.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../brick_game/tetris/tetrisgame.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'tetrisgame.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_TetrisGame_t {
    QByteArrayData data[13];
    char stringdata0[146];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TetrisGame_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TetrisGame_t qt_meta_stringdata_TetrisGame = {
    {
QT_MOC_LITERAL(0, 0, 10), // "TetrisGame"
QT_MOC_LITERAL(1, 11, 11), // "needRepaint"
QT_MOC_LITERAL(2, 23, 0), // ""
QT_MOC_LITERAL(3, 24, 12), // "scoreChanged"
QT_MOC_LITERAL(4, 37, 8), // "newScore"
QT_MOC_LITERAL(5, 46, 16), // "highscoreChanged"
QT_MOC_LITERAL(6, 63, 12), // "levelChanged"
QT_MOC_LITERAL(7, 76, 8), // "newLevel"
QT_MOC_LITERAL(8, 85, 16), // "nextPieceChanged"
QT_MOC_LITERAL(9, 102, 15), // "requestGameMenu"
QT_MOC_LITERAL(10, 118, 14), // "handleKeyEvent"
QT_MOC_LITERAL(11, 133, 3), // "key"
QT_MOC_LITERAL(12, 137, 8) // "gameLoop"

    },
    "TetrisGame\0needRepaint\0\0scoreChanged\0"
    "newScore\0highscoreChanged\0levelChanged\0"
    "newLevel\0nextPieceChanged\0requestGameMenu\0"
    "handleKeyEvent\0key\0gameLoop"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TetrisGame[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x06 /* Public */,
       3,    1,   55,    2, 0x06 /* Public */,
       5,    1,   58,    2, 0x06 /* Public */,
       6,    1,   61,    2, 0x06 /* Public */,
       8,    0,   64,    2, 0x06 /* Public */,
       9,    0,   65,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      10,    1,   66,    2, 0x0a /* Public */,
      12,    0,   69,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    4,
    QMetaType::Void, QMetaType::Int,    4,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void,

       0        // eod
};

void TetrisGame::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TetrisGame *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->needRepaint(); break;
        case 1: _t->scoreChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 2: _t->highscoreChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 3: _t->levelChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 4: _t->nextPieceChanged(); break;
        case 5: _t->requestGameMenu(); break;
        case 6: _t->handleKeyEvent((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->gameLoop(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (TetrisGame::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TetrisGame::needRepaint)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (TetrisGame::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TetrisGame::scoreChanged)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (TetrisGame::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TetrisGame::highscoreChanged)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (TetrisGame::*)(int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TetrisGame::levelChanged)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (TetrisGame::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TetrisGame::nextPieceChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (TetrisGame::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TetrisGame::requestGameMenu)) {
                *result = 5;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject TetrisGame::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_TetrisGame.data,
    qt_meta_data_TetrisGame,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TetrisGame::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TetrisGame::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TetrisGame.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int TetrisGame::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void TetrisGame::needRepaint()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void TetrisGame::scoreChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void TetrisGame::highscoreChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void TetrisGame::levelChanged(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void TetrisGame::nextPieceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void TetrisGame::requestGameMenu()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
