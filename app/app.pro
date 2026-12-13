# UrbanFix - EXECUTÁVEL (raiz de composição das 3 camadas, Sprint 10)
# Liga as três DLLs e entrega o controle ao FrameworkUrbanFix.

QT += core gui widgets
TEMPLATE = app
CONFIG += c++17

TARGET = UrbanFix

include($$PWD/../componentes.pri)

HEADERS += \
    politica_ouro_preto.h \
    aplicacao_urbanfix.h

SOURCES += \
    main.cpp
