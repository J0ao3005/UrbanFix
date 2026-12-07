#ifndef UNIT_FILTRO_HISTORICO
#define UNIT_FILTRO_HISTORICO

// Testes unitários da classe FiltroHistorico (src/dominio/filtro_historico.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_FiltroHistorico_constructor(void);
void unit_FiltroHistorico_copyConstructor(void);
void unit_FiltroHistorico_operatorAssign(void);
void unit_FiltroHistorico_destructor(void);
void unit_FiltroHistorico_start(void);
void unit_FiltroHistorico_end(void);
void unit_FiltroHistorico_citizenId(void);
void unit_FiltroHistorico_teamId(void);

/** Executa todos os testes unitários de FiltroHistorico. */
void run_unit_tests_FiltroHistorico(void);

#endif
