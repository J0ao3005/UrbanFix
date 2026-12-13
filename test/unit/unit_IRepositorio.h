#ifndef UNIT_I_REPOSITORIO
#define UNIT_I_REPOSITORIO

// Testes unitários da classe IRepositorio (src/persistencia/i_repositorio.h, interface).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_IRepositorio_constructor(void);
void unit_IRepositorio_destructor(void);
void unit_IRepositorio_clear(void);
void unit_IRepositorio_newId(void);
void unit_IRepositorio_setStorage(void);
void unit_IRepositorio_storage(void);
void unit_IRepositorio_users(void);
void unit_IRepositorio_occurrences(void);
void unit_IRepositorio_executions(void);
void unit_IRepositorio_pendingSlas(void);
void unit_IRepositorio_alerts(void);
void unit_IRepositorio_addUser(void);
void unit_IRepositorio_addOccurrence(void);
void unit_IRepositorio_updateOccurrenceStatus(void);
void unit_IRepositorio_addExecution(void);
void unit_IRepositorio_addPendingSla(void);
void unit_IRepositorio_updatePendingSlaStatus(void);
void unit_IRepositorio_addAlert(void);
void unit_IRepositorio_countActiveByTeam(void);
void unit_IRepositorio_countHeavyByTeamAndDate(void);
void unit_IRepositorio_findUser(void);
void unit_IRepositorio_findOccurrence(void);
void unit_IRepositorio_findPendingSla(void);
void unit_IRepositorio_findExecution(void);
void unit_IRepositorio_teamExists(void);
void unit_IRepositorio_hasActiveService(void);
void unit_IRepositorio_hasOpenPending(void);

/** Executa todos os testes unitários de IRepositorio. */
void run_unit_tests_IRepositorio(void);

#endif
