#ifndef UNIT_SERVICO
#define UNIT_SERVICO

// Testes unitários da classe Servico (src/servicos/servico.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Servico_constructor(void);
void unit_Servico_destructor(void);
void unit_Servico_add(void);
void unit_Servico_remove(void);
void unit_Servico_session(void);
void unit_Servico_user(void);

/** Executa todos os testes unitários de Servico. */
void run_unit_tests_Servico(void);

#endif
