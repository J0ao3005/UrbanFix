# UrbanFixDados - componente de ACESSO A DADOS (Sprint 10)
# DLL com o banco SQLite (Qt SQL) e os Data Mappers. Não conhece a lógica de negócio:
# só implementa o contrato IAcessoDados (src/persistencia/i_acesso_dados.h).

QT -= gui
QT += sql
TEMPLATE = lib
CONFIG += c++17 shared

TARGET = UrbanFixDados
DEFINES += URBANFIX_DADOS_LIBRARY

INCLUDEPATH += $$PWD/include $$PWD/src $$PWD/../src/persistencia

HEADERS += \
    include/urbanfix_dados_global.h \
    include/fabrica_acesso_dados.h \
    ../src/persistencia/i_acesso_dados.h \
    src/conexao_banco.h \
    src/mapeadores_sql.h \
    src/acesso_dados_sqlite.h

SOURCES += \
    src/conexao_banco.cpp \
    src/mapeadores_sql.cpp \
    src/acesso_dados_sqlite.cpp
