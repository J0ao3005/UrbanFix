#ifndef UNIT_I_SERVICO_OCORRENCIAS
#define UNIT_I_SERVICO_OCORRENCIAS

// Testes unitários da classe IServicoOcorrencias (src/api/i_servico_ocorrencias.h, interface).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_IServicoOcorrencias_constructor(void);
void unit_IServicoOcorrencias_destructor(void);
void unit_IServicoOcorrencias_registrar(void);
void unit_IServicoOcorrencias_query(void);
void unit_IServicoOcorrencias_add(void);

/** Executa todos os testes unitários de IServicoOcorrencias. */
void run_unit_tests_IServicoOcorrencias(void);

#endif
