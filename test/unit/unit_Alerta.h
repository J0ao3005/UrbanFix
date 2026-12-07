#ifndef UNIT_ALERTA
#define UNIT_ALERTA

// Testes unitários da classe Alerta (src/dominio/alerta.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Alerta_constructor(void);
void unit_Alerta_copyConstructor(void);
void unit_Alerta_operatorAssign(void);
void unit_Alerta_destructor(void);
void unit_Alerta_recipientId(void);
void unit_Alerta_pendingSlaId(void);

/** Executa todos os testes unitários de Alerta. */
void run_unit_tests_Alerta(void);

#endif
