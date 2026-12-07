#ifndef UNIT_FILTRO_ALERTA
#define UNIT_FILTRO_ALERTA

// Testes unitários da classe FiltroAlerta (src/dominio/filtro_alerta.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_FiltroAlerta_constructor(void);
void unit_FiltroAlerta_copyConstructor(void);
void unit_FiltroAlerta_operatorAssign(void);
void unit_FiltroAlerta_destructor(void);

/** Executa todos os testes unitários de FiltroAlerta. */
void run_unit_tests_FiltroAlerta(void);

#endif
