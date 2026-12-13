#ifndef UNIT_SERVICO_ORDENS_SERVICO
#define UNIT_SERVICO_ORDENS_SERVICO

// Testes unitários da classe ServicoOrdensServico (src/servicos/servico_ordens_servico.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_ServicoOrdensServico_constructor(void);
void unit_ServicoOrdensServico_destructor(void);
void unit_ServicoOrdensServico_listPending(void);
void unit_ServicoOrdensServico_record(void);
void unit_ServicoOrdensServico_recordLote(void);
void unit_ServicoOrdensServico_resolutionTime(void);
void unit_ServicoOrdensServico_queryHistorico(void);
void unit_ServicoOrdensServico_slaPercentage(void);
void unit_ServicoOrdensServico_generatePendingAlerts(void);
void unit_ServicoOrdensServico_queryAlertas(void);
void unit_ServicoOrdensServico_pendingSla(void);
void unit_ServicoOrdensServico_setSlaHours(void);
void unit_ServicoOrdensServico_slaHours(void);

/** Executa todos os testes unitários de ServicoOrdensServico. */
void run_unit_tests_ServicoOrdensServico(void);

#endif
