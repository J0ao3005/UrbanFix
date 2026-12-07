#ifndef UNIT_DADOS_OCORRENCIA
#define UNIT_DADOS_OCORRENCIA

// Testes unitários da classe DadosOcorrencia (src/dominio/dados_ocorrencia.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_DadosOcorrencia_constructor(void);
void unit_DadosOcorrencia_copyConstructor(void);
void unit_DadosOcorrencia_operatorAssign(void);
void unit_DadosOcorrencia_destructor(void);
void unit_DadosOcorrencia_title(void);
void unit_DadosOcorrencia_date(void);
void unit_DadosOcorrencia_startTime(void);
void unit_DadosOcorrencia_place(void);
void unit_DadosOcorrencia_photo(void);
void unit_DadosOcorrencia_category(void);
void unit_DadosOcorrencia_weight(void);
void unit_DadosOcorrencia_teamId(void);
void unit_DadosOcorrencia_validStartTime(void);
void unit_DadosOcorrencia_limitTime(void);

/** Executa todos os testes unitários de DadosOcorrencia. */
void run_unit_tests_DadosOcorrencia(void);

#endif
