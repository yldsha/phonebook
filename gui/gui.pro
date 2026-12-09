TEMPLATE = app
TARGET = phonebook_gui

QT += widgets
CONFIG += c++17

SOURCES += main.cpp

macx {
    QMAKE_LIBS_OPENGL = -framework OpenGL
    CONFIG += sdk_no_version_check
}