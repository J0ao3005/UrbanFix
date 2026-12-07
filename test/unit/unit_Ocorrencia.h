#ifndef UNIT_OCORRENCIA
#define UNIT_OCORRENCIA

// Testes unitários da classe Ocorrencia (src/dominio/ocorrencia.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Ocorrencia_constructor(void);
void unit_Ocorrencia_copyConstructor(void);
void unit_Ocorrencia_operatorAssign(void);
void unit_Ocorrencia_destructor(void);
void unit_Ocorrencia_id(void);
void unit_Ocorrencia_citizenId(void);
void unit_Ocorrencia_teamId(void);
void unit_Ocorrencia_details(void);
void unit_Ocorrencia_weight(void);
void unit_Ocorrencia_status(void);

/** Executa todos os testes unitários de Ocorrencia. */
void run_unit_tests_Ocorrencia(void);

#endif
