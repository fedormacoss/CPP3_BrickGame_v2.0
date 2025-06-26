# Enable debug information
CONFIG += debug

# Separate debug info
QMAKE_CXXFLAGS += -g
QMAKE_LFLAGS += -g

# Disable optimizations for better debugging
QMAKE_CXXFLAGS_DEBUG -= -O2
QMAKE_CXXFLAGS_DEBUG += -O0

QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11
DEFINES += QT_DEPRECATED_WARNINGS

# Исходные файлы
SOURCES += \
    main.cc \
    gui/desktop/mainwindow.cc \
    gui/desktop/initwindow.cc \
    gui/desktop/gamewindow.cc \
    gui/desktop/gamehelpwindow.cc \
    brick_game/help/input.cc \
    brick_game/snake/game.cc \
    brick_game/tetris/tetrisgame.cc

# Заголовочные файлы
HEADERS += \
    gui/desktop/mainwindow.h \
    gui/cli/snake_Console.h \
    gui/cli/tetris_console.h \
    gui/desktop/initwindow.h \
    gui/desktop/gamewindow.h \
    gui/desktop/gamehelpwindow.h \
    brick_game/snake/game.h \
    brick_game/help/input.h \
    brick_game/tetris/tetrisgame.h

# Настройки установки
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# --- Добавленные настройки ---
# Пути для промежуточных файлов
OBJECTS_DIR = build/obj
MOC_DIR = build/moc
RCC_DIR = build/rcc
UI_DIR = build/ui

# Создаем папки при запуске qmake
!buildtools:!exists($$OBJECTS_DIR) {
    system(mkdir -p $$OBJECTS_DIR)
}
!buildtools:!exists($$MOC_DIR) {
    system(mkdir -p $$MOC_DIR)
}

# Добавляем пути для include
INCLUDEPATH += $$PWD/gui/desktop \
               $$PWD/brick_game/snake \
               $$PWD/brick_game/tetris \
               $$PWD/brick_game/help

# Для лучшей отладки в VSCode
# QMAKE_CXXFLAGS += -fdiagnostics-absolute-paths
QMAKE_CXXFLAGS += -fdiagnostics-color=always