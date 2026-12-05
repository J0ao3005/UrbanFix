QT += core gui widgets
TEMPLATE = app
CONFIG += c++17

TARGET = UrbanFixGUI

INCLUDEPATH += $$PWD/../core/include
LIBS += -L$$OUT_PWD/../core/release -lUrbanFixCore

HEADERS += \
    mainwindow.h

SOURCES += \
    main.cpp \
    mainwindow.cpp

FORMS += \
    mainwindow.ui