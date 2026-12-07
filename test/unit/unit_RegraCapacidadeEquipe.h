#ifndef UNIT_REGRA_CAPACIDADE_EQUIPE
#define UNIT_REGRA_CAPACIDADE_EQUIPE

// Testes unitários da classe RegraCapacidadeEquipe (src/servicos/regra_capacidade_equipe.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_RegraCapacidadeEquipe_constructor(void);
void unit_RegraCapacidadeEquipe_destructor(void);
void unit_RegraCapacidadeEquipe_allows(void);
void unit_RegraCapacidadeEquipe_maxActive(void);
void unit_RegraCapacidadeEquipe_maxHeavyPerDay(void);

/** Executa todos os testes unitários de RegraCapacidadeEquipe. */
void run_unit_tests_RegraCapacidadeEquipe(void);

#endif
