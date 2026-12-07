#ifndef UNIT_COLECAO
#define UNIT_COLECAO

// Testes unitários da classe Colecao (src/dominio/colecao.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Colecao_constructor(void);
void unit_Colecao_copyConstructor(void);
void unit_Colecao_operatorAssign(void);
void unit_Colecao_destructor(void);
void unit_Colecao_add(void);
void unit_Colecao_set(void);
void unit_Colecao_at(void);
void unit_Colecao_iterator(void);
void unit_Colecao_size(void);
void unit_Colecao_empty(void);

/** Executa todos os testes unitários de Colecao. */
void run_unit_tests_Colecao(void);

#endif
