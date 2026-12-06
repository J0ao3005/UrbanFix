QT -= gui
TEMPLATE = lib
CONFIG += c++17 shared

TARGET = UrbanFixCore
DEFINES += URBANFIX_CORE_LIBRARY

INCLUDEPATH += $$PWD/include

HEADERS += \
    include/urbanfix_global.h \
    include/i_nucleo_urbanfix.h \
    src/constantes.h \
    src/data.h \
    src/dados_usuario.h \
    src/usuario.h \
    src/sessao.h \
    src/dados_ocorrencia.h \
    src/ocorrencia.h \
    src/execucao_os.h \
    src/pendencia_sla.h \
    src/alerta.h \
    src/colecao.h \
    src/regra.h \
    src/consulta.h \
    src/filtro_ocorrencia.h \
    src/filtro_historico.h \
    src/filtro_alerta.h \
    src/regra_capacidade_equipe.h \
    src/i_repositorio.h \
    src/repositorio.h \
    src/i_servico.h \
    src/i_servico_usuarios.h \
    src/i_servico_ocorrencias.h \
    src/i_servico_ordens_servico.h \
    src/servico.h \
    src/servico_usuarios.h \
    src/servico_ocorrencias.h \
    src/servico_ordens_servico.h \
    src/utilitarios.h \
    src/fabrica.h

SOURCES += \
    src/nucleo_urbanfix_impl.cpp \
    src/data.cpp \
    src/dados_usuario.cpp \
    src/usuario.cpp \
    src/sessao.cpp \
    src/dados_ocorrencia.cpp \
    src/ocorrencia.cpp \
    src/execucao_os.cpp \
    src/pendencia_sla.cpp \
    src/alerta.cpp \
    src/filtro_ocorrencia.cpp \
    src/filtro_historico.cpp \
    src/filtro_alerta.cpp \
    src/regra_capacidade_equipe.cpp \
    src/repositorio.cpp \
    src/servico.cpp \
    src/servico_usuarios.cpp \
    src/servico_ocorrencias.cpp \
    src/servico_ordens_servico.cpp \
    src/utilitarios.cpp \
    src/fabrica.cpp