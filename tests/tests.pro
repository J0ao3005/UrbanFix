QT += core gui widgets testlib
TEMPLATE = app
CONFIG += c++17 console
CONFIG -= app_bundle

TARGET = UrbanFixGuiTests

INCLUDEPATH += $$PWD/../core/include $$PWD/../gui
LIBS += -L$$OUT_PWD/../core/release -lUrbanFixCore

HEADERS += \
    ../gui/mainwindow.h \
    tst_urbanfix.h

SOURCES += \
    ../gui/mainwindow.cpp \
    tst_urbanfix.cpp

FORMS += \
    ../gui/mainwindow.ui