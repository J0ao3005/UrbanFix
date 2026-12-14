#ifndef URBANFIX_CONVERSOR_REGISTROS_H
#define URBANFIX_CONVERSOR_REGISTROS_H

/**
 * \file conversor_registros.h
 * \brief Conversão entre as entidades do domínio e os registros do banco (Sprint 10).
 *
 * É a metade do Data Mapper que fica do lado do negócio: transforma cada entidade
 * (Usuario, Ocorrencia...) no registro simples gravado pelo componente de dados, e o
 * registro lido de volta na entidade. As entidades continuam sem saber que existe banco.
 * Datas são gravadas como texto aaaa-mm-dd ("" para data nula).
 */

#include <string>

#include "alerta.h"
#include "data.h"
#include "execucao_os.h"
#include "i_acesso_dados.h"
#include "ocorrencia.h"
#include "pendencia_sla.h"
#include "usuario.h"

/** Entrada: data. Saída: texto aaaa-mm-dd ("" se a data for nula). */
std::string dataParaRegistro(const Data& data);

/** Entrada: texto aaaa-mm-dd ou dd/mm/aaaa. Saída: a data (nula se vazio ou inválido). */
Data registroParaData(const std::string& texto);

/** Entrada: usuário. Saída: registro da tabela usuarios. */
RegistroUsuario paraRegistro(const Usuario& usuario);
/** Entrada: ocorrência. Saída: registro da tabela ocorrencias. */
RegistroOcorrencia paraRegistro(const Ocorrencia& ocorrencia);
/** Entrada: execução de OS. Saída: registro da tabela execucoes. */
RegistroExecucao paraRegistro(const ExecucaoOS& execucao);
/** Entrada: pendência de SLA. Saída: registro da tabela pendencias_sla. */
RegistroPendencia paraRegistro(const PendenciaSLA& pendencia);
/** Entrada: alerta. Saída: registro da tabela alertas. */
RegistroAlerta paraRegistro(const Alerta& alerta);

/** Entrada: registro lido do banco. Saída: o usuário. */
Usuario paraUsuario(const RegistroUsuario& registro);
/** Entrada: registro lido do banco. Saída: a ocorrência. */
Ocorrencia paraOcorrencia(const RegistroOcorrencia& registro);
/** Entrada: registro lido do banco. Saída: a execução de OS (com equipe e instante do registro). */
ExecucaoOS paraExecucao(const RegistroExecucao& registro);
/** Entrada: registro lido do banco. Saída: a pendência de SLA. */
PendenciaSLA paraPendencia(const RegistroPendencia& registro);
/** Entrada: registro lido do banco. Saída: o alerta. */
Alerta paraAlerta(const RegistroAlerta& registro);

#endif
