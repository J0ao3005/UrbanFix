# UrbanFixGuiTests - QTest (Sprint 10)
#   TstComponentes : DLLs de dados e de negócio e o framework de inversão de controle
#   TstAceitacao   : cenários BDD de aceitação executados na GUI
# Os testes montam a aplicação como o executável: dados -> negócio -> janela, por injeção.

QT += core gui widgets testlib
TEMPLATE = app
CONFIG += c++17 console
CONFIG -= app_bundle

TARGET = UrbanFixGuiTests

include($$PWD/../componentes.pri)

HEADERS += \
    bdd_qtest.h \
    tst_componentes.h \
    tst_aceitacao.h

SOURCES += \
    main.cpp \
    tst_componentes.cpp \
    tst_aceitacao.cpp
