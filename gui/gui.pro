# UrbanFixGUI - componente de APRESENTAÇÃO (Sprint 10)
# DLL com a janela desenhada no Qt Designer. Só conhece a fachada INucleoUrbanFix
# (chamadas virtuais), então NÃO é ligada à DLL de negócio: o núcleo chega injetado.

QT += core gui widgets
TEMPLATE = lib
CONFIG += c++17 shared

TARGET = UrbanFixGUI
DEFINES += URBANFIX_GUI_LIBRARY

INCLUDEPATH += $$PWD/../core/include

HEADERS += \
    urbanfix_gui_global.h \
    janela_principal.h \
    mainwindow.h

SOURCES += \
    mainwindow.cpp

FORMS += \
    mainwindow.ui
