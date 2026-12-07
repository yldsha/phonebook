TEMPLATE = app
TARGET = phonebook
CONFIG += console c++17
CONFIG -= qt app_bundle

INCLUDEPATH += ../core

SOURCES += \
    main.cpp \
    consoleui.cpp \
    ../core/date.cpp \
    ../core/contact.cpp \
    ../core/validator.cpp \
    ../core/filestorage.cpp \
    ../core/phonebook.cpp

HEADERS += \
    ../core/date.h \
    ../core/contact.h \
    ../core/validator.h \
    ../core/contactStorage.h \
    ../core/filestorage.h \
    ../core/phonebook.h \
    consoleui.h

macx {
    CONFIG += sdk_no_version_check
}