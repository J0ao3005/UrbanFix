# UrbanFix - componente de lógica de negócio (Sprints 7 a 10)
# Lista ÚNICA dos arquivos do componente, compartilhada pelo qmake (core/core.pro).
# O Makefile da raiz usa as mesmas pastas, então os dois builds compilam o mesmo código.
#
# Camadas: api (interfaces e fábrica abstrata), dominio (objetos de valor),
# persistencia (Repositorio, que grava no banco injetado pelo contrato IAcessoDados)
# e servicos (regras de negócio e fábrica concreta).

INCLUDEPATH += \
    $$PWD/api \
    $$PWD/dominio \
    $$PWD/persistencia \
    $$PWD/servicos

HEADERS += \
    $$PWD/api/consulta.h \
    $$PWD/api/i_fabrica_urbanfix.h \
    $$PWD/api/i_servico.h \
    $$PWD/api/i_servico_ocorrencias.h \
    $$PWD/api/i_servico_ordens_servico.h \
    $$PWD/api/i_servico_usuarios.h \
    $$PWD/api/i_sistema.h \
    $$PWD/api/regra.h \
    $$PWD/dominio/alerta.h \
    $$PWD/dominio/colecao.h \
    $$PWD/dominio/constantes.h \
    $$PWD/dominio/dados_ocorrencia.h \
    $$PWD/dominio/dados_usuario.h \
    $$PWD/dominio/data.h \
    $$PWD/dominio/execucao_os.h \
    $$PWD/dominio/filtro_alerta.h \
    $$PWD/dominio/filtro_historico.h \
    $$PWD/dominio/filtro_ocorrencia.h \
    $$PWD/dominio/handle_body.h \
    $$PWD/dominio/handle_body_apoio.h \
    $$PWD/dominio/ocorrencia.h \
    $$PWD/dominio/pendencia_sla.h \
    $$PWD/dominio/sessao.h \
    $$PWD/dominio/usuario.h \
    $$PWD/dominio/utilitarios.h \
    $$PWD/persistencia/conversor_registros.h \
    $$PWD/persistencia/i_acesso_dados.h \
    $$PWD/persistencia/i_repositorio.h \
    $$PWD/persistencia/repositorio.h \
    $$PWD/servicos/fabrica.h \
    $$PWD/servicos/fabrica_urbanfix.h \
    $$PWD/servicos/regra_capacidade_equipe.h \
    $$PWD/servicos/servico.h \
    $$PWD/servicos/servico_ocorrencias.h \
    $$PWD/servicos/servico_ordens_servico.h \
    $$PWD/servicos/servico_usuarios.h \
    $$PWD/servicos/sistema_composto.h \
    $$PWD/servicos/sistema_equipe.h

SOURCES += \
    $$PWD/dominio/alerta.cpp \
    $$PWD/dominio/dados_ocorrencia.cpp \
    $$PWD/dominio/dados_usuario.cpp \
    $$PWD/dominio/data.cpp \
    $$PWD/dominio/execucao_os.cpp \
    $$PWD/dominio/filtro_alerta.cpp \
    $$PWD/dominio/filtro_historico.cpp \
    $$PWD/dominio/filtro_ocorrencia.cpp \
    $$PWD/dominio/ocorrencia.cpp \
    $$PWD/dominio/pendencia_sla.cpp \
    $$PWD/dominio/sessao.cpp \
    $$PWD/dominio/usuario.cpp \
    $$PWD/dominio/utilitarios.cpp \
    $$PWD/persistencia/conversor_registros.cpp \
    $$PWD/persistencia/repositorio.cpp \
    $$PWD/servicos/fabrica.cpp \
    $$PWD/servicos/fabrica_urbanfix.cpp \
    $$PWD/servicos/regra_capacidade_equipe.cpp \
    $$PWD/servicos/servico.cpp \
    $$PWD/servicos/servico_ocorrencias.cpp \
    $$PWD/servicos/servico_ordens_servico.cpp \
    $$PWD/servicos/servico_usuarios.cpp \
    $$PWD/servicos/sistema_composto.cpp \
    $$PWD/servicos/sistema_equipe.cpp
