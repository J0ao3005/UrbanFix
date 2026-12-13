QT -= gui
TEMPLATE = lib
CONFIG += c++17 shared

TARGET = UrbanFixCore
DEFINES += URBANFIX_CORE_LIBRARY

# Fronteira pública da DLL (fachada INucleoUrbanFix, DTOs e o framework de inversão de controle)
INCLUDEPATH += $$PWD/include

HEADERS += \
    include/urbanfix_global.h \
    include/i_nucleo_urbanfix.h \
    include/framework_urbanfix.h

# Fachada da DLL (adaptador entre os DTOs e a API do componente)
SOURCES += \
    src/nucleo_urbanfix_impl.cpp

# Componente do núcleo: as camadas são compiladas direto de ../src (sem cópia)
include($$PWD/../src/urbanfix.pri)
