#ifndef UNIT_TESTS_H
#define UNIT_TESTS_H

// Testes unitários: cada função verifica uma classe isoladamente, incluindo os
// membros da forma canônica (construtor padrão, construtor de cópia, operador de
// atribuição e destrutor).
// Todas as funções têm a mesma interface:
//   Entradas: nenhuma.
//   Saída: nenhuma. Imprimem "[ok] <classe>" se todas as verificações passarem;
//          se alguma falhar, o assert interrompe o programa indicando arquivo e linha.

/** Testa Data: validade, comparação, conversão de horário e instantes. */
void unitData();
/** Testa DadosUsuario: construtores, cópia, atribuição e consultas. */
void unitDadosUsuario();
/** Testa Usuario: construtores e cópia profunda. */
void unitUsuario();
/** Testa Sessao: cópia rasa (aponta para o mesmo Usuario). */
void unitSessao();
/** Testa DadosOcorrencia: consultas, validStartTime e limitTime. */
void unitDadosOcorrencia();
/** Testa Ocorrencia: construtores, cópia e consultas. */
void unitOcorrencia();
/** Testa ExecucaoOS: construtores, cópia e attach. */
void unitExecucaoOS();
/** Testa PendenciaSLA: construtores, cópia e setStatus. */
void unitPendenciaSLA();
/** Testa Alerta: construtores e cópia. */
void unitAlerta();
/** Testa FiltroOcorrencia, FiltroHistorico e FiltroAlerta. */
void unitFiltros();
/** Testa Colecao: operações, cópia profunda e exceções de índice. */
void unitColecao();
/** Testa Iterador: percurso, cópia rasa e exceção no fim. */
void unitIterador();
/** Testa Repositorio: singleton, buscas, contagens e clear. */
void unitRepositorio();
/** Testa Servico: abertura e encerramento de sessões, ids únicos. */
void unitServico();
/** Testa RegraCapacidadeEquipe: limites de ativas e de pesados por dia. */
void unitRegraCapacidadeEquipe();

/** Executa todos os testes unitários acima, em sequência. */
void runUnitTests();

#endif
