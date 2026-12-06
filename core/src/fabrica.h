#ifndef URBANFIX_FABRICA_H
#define URBANFIX_FABRICA_H

#include "dados_ocorrencia.h"
#include "i_servico_ocorrencias.h"
#include "i_servico_ordens_servico.h"
#include "i_servico_usuarios.h"
#include "regra.h"

// Fábrica (funções de escopo global): é o ÚNICO ponto do programa cliente que conhece
// as classes concretas. A aplicação e os testes trabalham só com as interfaces.
// Os objetos são criados com new; o chamador é o dono e os libera com delete
// pela própria interface (os destrutores são virtuais).

/** Entradas: nenhuma. Saída: novo serviço de usuários (classe concreta ServicoUsuarios). */
IServicoUsuarios* criarServicoUsuarios();

/** Entradas: nenhuma. Saída: novo serviço de ocorrências (classe concreta ServicoOcorrencias). */
IServicoOcorrencias* criarServicoOcorrencias();

/** Entradas: nenhuma. Saída: novo serviço de ordens de serviço (classe concreta ServicoOrdensServico). */
IServicoOrdensServico* criarServicoOrdensServico();

/**
 * Cria a regra de capacidade da prefeitura (seção 3.2 do Projeto da API).
 * Entradas: maxAtivas (padrão 5) e maxPesadosDia (padrão 1).
 * Saída: nova regra (classe concreta RegraCapacidadeEquipe) vista pela interface Regra.
 */
Regra<DadosOcorrencia>* criarRegraCapacidadeEquipe(int maxAtivas = 5, int maxPesadosDia = 1);

#endif
