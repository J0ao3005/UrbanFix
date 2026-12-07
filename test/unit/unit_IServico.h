#ifndef UNIT_I_SERVICO
#define UNIT_I_SERVICO

// Testes unitários da classe IServico (src/api/i_servico.h, interface).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_IServico_constructor(void);
void unit_IServico_destructor(void);
void unit_IServico_add(void);
void unit_IServico_remove(void);

/** Executa todos os testes unitários de IServico. */
void run_unit_tests_IServico(void);

#endif
