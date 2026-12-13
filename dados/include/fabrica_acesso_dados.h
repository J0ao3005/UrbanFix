#ifndef URBANFIX_FABRICA_ACESSO_DADOS_H
#define URBANFIX_FABRICA_ACESSO_DADOS_H

/**
 * \file fabrica_acesso_dados.h
 * \brief Fronteira pública do componente de ACESSO A DADOS (UrbanFixDados).
 *
 * É tudo o que o executável precisa conhecer deste componente: duas funções de
 * criação/destruição. O objeto devolvido é visto só pela interface IAcessoDados
 * (i_acesso_dados.h) e é injetado no núcleo de negócio; ninguém fora desta DLL
 * conhece o SQLite nem as classes concretas.
 */

#include "urbanfix_dados_global.h"
#include "i_acesso_dados.h"

/**
 * Cria o acesso a dados em SQLite e garante que as tabelas existam.
 * Entrada: caminhoArquivo - arquivo do banco (criado se não existir) ou ":memory:" para um
 *          banco só em memória (usado pelos testes).
 * Saída: objeto de acesso a dados (pertence a quem chamou; libere com destruirAcessoDados).
 *        Use IAcessoDados::pronto() para saber se o banco abriu.
 */
extern "C" URBANFIX_DADOS_EXPORT IAcessoDados* criarAcessoDadosSqlite(const char* caminhoArquivo);

/**
 * Libera um objeto criado por criarAcessoDadosSqlite (fecha o banco quando é o último).
 * Entrada: acesso a dados (nulo é aceito e ignorado). Saída: nenhuma.
 */
extern "C" URBANFIX_DADOS_EXPORT void destruirAcessoDados(IAcessoDados* dados);

#endif // URBANFIX_FABRICA_ACESSO_DADOS_H
