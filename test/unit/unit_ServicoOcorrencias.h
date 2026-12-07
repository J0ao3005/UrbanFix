#ifndef UNIT_SERVICO_OCORRENCIAS
#define UNIT_SERVICO_OCORRENCIAS

// Testes unitários da classe ServicoOcorrencias (src/servicos/servico_ocorrencias.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_ServicoOcorrencias_constructor(void);
void unit_ServicoOcorrencias_destructor(void);
void unit_ServicoOcorrencias_add(void);
void unit_ServicoOcorrencias_registrar(void);
void unit_ServicoOcorrencias_query(void);

/** Executa todos os testes unitários de ServicoOcorrencias. */
void run_unit_tests_ServicoOcorrencias(void);

#endif
