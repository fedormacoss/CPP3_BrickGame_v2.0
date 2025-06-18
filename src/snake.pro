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
    brick_game/snake/game.cc

# Заголовочные файлы
HEADERS += \
    gui/desktop/mainwindow.h \
    gui/desktop/initwindow.h \
    gui/desktop/gamewindow.h \
    gui/desktop/gamehelpwindow.h \
    brick_game/snake/game.h \
    brick_game/help/input.h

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