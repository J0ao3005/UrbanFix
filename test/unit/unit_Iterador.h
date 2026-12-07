#ifndef UNIT_ITERADOR
#define UNIT_ITERADOR

// Testes unitários da classe Iterador (src/dominio/colecao.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Iterador_constructor(void);
void unit_Iterador_copyConstructor(void);
void unit_Iterador_operatorAssign(void);
void unit_Iterador_destructor(void);
void unit_Iterador_hasNext(void);
void unit_Iterador_next(void);

/** Executa todos os testes unitários de Iterador. */
void run_unit_tests_Iterador(void);

#endif
