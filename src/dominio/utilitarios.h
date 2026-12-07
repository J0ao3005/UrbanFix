#ifndef URBANFIX_UTILITARIOS_H
#define URBANFIX_UTILITARIOS_H

#include <string>

#include "data.h"

// Funções de escopo global com as verificações de domínio que se repetiam nos
// serviços e na interface de console (um único lugar para cada regra).

/**
 * Remove espaços, tabulações e quebras de linha das pontas.
 * Entrada: texto.
 * Saída: o texto sem os espaços das pontas ("" se só havia espaços).
 */
std::string aparar(const std::string& texto);

/**
 * Converte texto em data.
 * Entradas:
 *   texto - "dd/mm/aaaa" ou "aaaa-mm-dd" (espaços nas pontas são ignorados); vazio = data nula
 *   data  - (saída) data lida
 * Saída: true se o texto está vazio (data = Data()) ou em um dos formatos (data recebe os
 *        valores, sem checar o calendário: use Data::valid()); false se o formato não for
 *        reconhecido (nesse caso 'data' não muda).
 */
bool textoParaData(const std::string& texto, Data& data);

/**
 * Verifica se uma data está num período.
 * Entradas: data, inicio e fim (Data() em inicio ou fim = sem limite daquele lado).
 * Saída: true se inicio <= data <= fim, considerando só os limites informados.
 */
bool dentroDoPeriodo(const Data& data, const Data& inicio, const Data& fim);

/**
 * Entrada: papel do usuário.
 * Saída: true se o papel enxerga todo o município (Gestor Publico ou Administrador).
 */
bool visaoTotal(const std::string& papel);

/**
 * Entrada: papel informado no cadastro.
 * Saída: true se o Administrador pode cadastrar esse papel (Cidadao, Equipe de Campo ou Gestor Publico).
 */
bool papelCadastravel(const std::string& papel);

/**
 * Entrada: papel do usuário.
 * Saída: true se o papel exige equipe vinculada (Equipe de Campo ou Gestor Publico).
 */
bool papelComEquipe(const std::string& papel);

/** Entrada: porte informado. Saída: true se for "Leve" ou "Pesado". */
bool porteValido(const std::string& porte);

/**
 * Entrada: situação informada pela Equipe de Campo.
 * Saída: true se for "Concluida", "Concluida com Atraso" ou "Impedida".
 */
bool situacaoExecucaoValida(const std::string& situacao);

#endif
