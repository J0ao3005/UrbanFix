#ifndef FUNCIONAL_TESTS_H
#define FUNCIONAL_TESTS_H

// Testes funcionais (regressivos) do UrbanFix. Cada função monta um cenário
// completo pela API pública, do cadastro ao resultado, e verifica com assert.

/**
 * Teste 1 - Administrador e Cidadão: cadastro de usuários e de ocorrências.
 * Cobre os CT-01/CT-02 de "Cadastrar usuário", "Cadastrar ocorrência urbana"
 * (exclusividade e RegraCapacidadeEquipe: 5 ativas, 1 Pesado/dia) e
 * "Consultar ocorrência urbana" (escopo por papel).
 * Entradas: nenhuma (o cenário é criado dentro da função; o Repositorio é limpo no início).
 * Saída: nenhuma. Imprime "[ok]" a cada verificação; se alguma falhar, o assert
 *        interrompe o programa indicando arquivo e linha.
 */
void cadastroFuncionalTest();

/**
 * Teste 2 - Equipe de Campo: atendimento das Ordens de Serviço.
 * Cobre os CT-01/CT-02 de "Registrar execução de OS" (individual e em lote,
 * exclusividade da equipe, tempo de resolução) e "Consultar histórico de OS e
 * cumprimento de SLA" (75,0% do CT-01; outro cidadão no CT-02).
 * Entradas: nenhuma (o cenário é criado dentro da função).
 * Saída: nenhuma. Imprime "[ok]" a cada verificação; assert interrompe se falhar.
 */
void atendimentoFuncionalTest();

/**
 * Teste 3 - Fluxo completo com todos os atores.
 * Cobre os CT-01/CT-02 de "Alertar sobre pendência de SLA", regras plugadas pela
 * prefeitura, duas equipes e dois gestores, pendência registrada por sistema externo,
 * tratamento das pendências e encerramento de sessões.
 * Entradas: nenhuma (o cenário é criado dentro da função).
 * Saída: nenhuma. Imprime "[ok]" a cada verificação; assert interrompe se falhar.
 */
void complexFuncionalTest();

#endif
