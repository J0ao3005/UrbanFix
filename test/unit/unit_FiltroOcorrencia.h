#ifndef UNIT_FILTRO_OCORRENCIA
#define UNIT_FILTRO_OCORRENCIA

// Testes unitários da classe FiltroOcorrencia (src/dominio/filtro_ocorrencia.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_FiltroOcorrencia_constructor(void);
void unit_FiltroOcorrencia_copyConstructor(void);
void unit_FiltroOcorrencia_operatorAssign(void);
void unit_FiltroOcorrencia_destructor(void);
void unit_FiltroOcorrencia_start(void);
void unit_FiltroOcorrencia_end(void);
void unit_FiltroOcorrencia_status(void);
void unit_FiltroOcorrencia_teamId(void);

/** Executa todos os testes unitários de FiltroOcorrencia. */
void run_unit_tests_FiltroOcorrencia(void);

#endif
