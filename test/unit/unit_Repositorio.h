#ifndef UNIT_REPOSITORIO
#define UNIT_REPOSITORIO

// Testes unitários da classe Repositorio (src/persistencia/repositorio.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Repositorio_constructor(void);
void unit_Repositorio_destructor(void);
void unit_Repositorio_instance(void);
void unit_Repositorio_clear(void);
void unit_Repositorio_newId(void);
void unit_Repositorio_users(void);
void unit_Repositorio_occurrences(void);
void unit_Repositorio_executions(void);
void unit_Repositorio_pendingSlas(void);
void unit_Repositorio_alerts(void);
void unit_Repositorio_addUser(void);
void unit_Repositorio_setStorage(void);
void unit_Repositorio_storage(void);
void unit_Repositorio_addOccurrence(void);
void unit_Repositorio_updateOccurrenceStatus(void);
void unit_Repositorio_addExecution(void);
void unit_Repositorio_addPendingSla(void);
void unit_Repositorio_updatePendingSlaStatus(void);
void unit_Repositorio_addAlert(void);
void unit_Repositorio_countActiveByTeam(void);
void unit_Repositorio_countHeavyByTeamAndDate(void);
void unit_Repositorio_findUser(void);
void unit_Repositorio_findOccurrence(void);
void unit_Repositorio_findPendingSla(void);
void unit_Repositorio_findExecution(void);
void unit_Repositorio_teamExists(void);
void unit_Repositorio_hasActiveService(void);
void unit_Repositorio_hasOpenPending(void);

/** Executa todos os testes unitários de Repositorio. */
void run_unit_tests_Repositorio(void);

#endif
