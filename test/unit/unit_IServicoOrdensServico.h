#ifndef UNIT_I_SERVICO_ORDENS_SERVICO
#define UNIT_I_SERVICO_ORDENS_SERVICO

// Testes unitários da classe IServicoOrdensServico (src/api/i_servico_ordens_servico.h, interface).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_IServicoOrdensServico_constructor(void);
void unit_IServicoOrdensServico_destructor(void);
void unit_IServicoOrdensServico_listPending(void);
void unit_IServicoOrdensServico_record(void);
void unit_IServicoOrdensServico_recordLote(void);
void unit_IServicoOrdensServico_resolutionTime(void);
void unit_IServicoOrdensServico_queryHistorico(void);
void unit_IServicoOrdensServico_slaPercentage(void);
void unit_IServicoOrdensServico_generatePendingAlerts(void);
void unit_IServicoOrdensServico_queryAlertas(void);
void unit_IServicoOrdensServico_pendingSla(void);
void unit_IServicoOrdensServico_setSlaHours(void);
void unit_IServicoOrdensServico_slaHours(void);

/** Executa todos os testes unitários de IServicoOrdensServico. */
void run_unit_tests_IServicoOrdensServico(void);

#endif
