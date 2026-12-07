#ifndef UNIT_PENDENCIA_S_L_A
#define UNIT_PENDENCIA_S_L_A

// Testes unitários da classe PendenciaSLA (src/dominio/pendencia_sla.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_PendenciaSLA_constructor(void);
void unit_PendenciaSLA_copyConstructor(void);
void unit_PendenciaSLA_operatorAssign(void);
void unit_PendenciaSLA_destructor(void);
void unit_PendenciaSLA_id(void);
void unit_PendenciaSLA_occurrenceId(void);
void unit_PendenciaSLA_teamId(void);
void unit_PendenciaSLA_status(void);
void unit_PendenciaSLA_setStatus(void);

/** Executa todos os testes unitários de PendenciaSLA. */
void run_unit_tests_PendenciaSLA(void);

#endif
