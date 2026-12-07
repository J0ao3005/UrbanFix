#ifndef UNIT_SESSAO
#define UNIT_SESSAO

// Testes unitários da classe Sessao (src/dominio/sessao.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Sessao_constructor(void);
void unit_Sessao_copyConstructor(void);
void unit_Sessao_operatorAssign(void);
void unit_Sessao_destructor(void);
void unit_Sessao_valid(void);
void unit_Sessao_user(void);

/** Executa todos os testes unitários de Sessao. */
void run_unit_tests_Sessao(void);

#endif
