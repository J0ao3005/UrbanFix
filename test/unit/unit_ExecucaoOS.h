#ifndef UNIT_EXECUCAO_O_S
#define UNIT_EXECUCAO_O_S

// Testes unitários da classe ExecucaoOS (src/dominio/execucao_os.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_ExecucaoOS_constructor(void);
void unit_ExecucaoOS_copyConstructor(void);
void unit_ExecucaoOS_operatorAssign(void);
void unit_ExecucaoOS_destructor(void);
void unit_ExecucaoOS_occurrenceId(void);
void unit_ExecucaoOS_status(void);
void unit_ExecucaoOS_proofPhoto(void);
void unit_ExecucaoOS_date(void);
void unit_ExecucaoOS_time(void);
void unit_ExecucaoOS_teamId(void);
void unit_ExecucaoOS_recordedAt(void);
void unit_ExecucaoOS_attach(void);

/** Executa todos os testes unitários de ExecucaoOS. */
void run_unit_tests_ExecucaoOS(void);

#endif
