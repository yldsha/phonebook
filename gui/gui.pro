TEMPLATE = app
TARGET = phonebook_gui

QT += widgets sql
CONFIG += c++17

INCLUDEPATH += ../core

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    contactdialog.cpp \
    postgresstorage.cpp \
    ../core/contact.cpp \
    ../core/date.cpp \
    ../core/validator.cpp \
    ../core/filestorage.cpp \
    ../core/phonebook.cpp

HEADERS += \
    mainwindow.h \
    contactdialog.h \
    postgresstorage.h

macx {
    QMAKE_LIBS_OPENGL = -framework OpenGL
    CONFIG += sdk_no_version_check
}