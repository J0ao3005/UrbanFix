#ifndef UNIT_COMPOSITE
#define UNIT_COMPOSITE

// Testes unitários do padrão Composite (Sprint 9): Sistema, SistemaEquipe e SistemaComposto.
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).
void unit_Composite_folha(void);
void unit_Composite_tresNiveis(void);
void unit_Composite_compostoVazio(void);
void unit_Composite_recusaCiclo(void);
void unit_Composite_recusaRepetido(void);
void unit_Composite_remove(void);
void unit_Composite_destruicaoEmQualquerOrdem(void);
void unit_Composite_fabrica(void);

/** Executa todos os testes unitários do Composite. */
void run_unit_tests_Composite(void);

#endif
