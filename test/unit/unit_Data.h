#ifndef UNIT_DATA
#define UNIT_DATA

// Testes unitários da classe Data (src/dominio/data.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Data_constructor(void);
void unit_Data_copyConstructor(void);
void unit_Data_operatorAssign(void);
void unit_Data_destructor(void);
void unit_Data_year(void);
void unit_Data_month(void);
void unit_Data_day(void);
void unit_Data_valid(void);
void unit_Data_isNull(void);
void unit_Data_key(void);
void unit_Data_toDays(void);
void unit_Data_toString(void);
void unit_Data_operatorEqual(void);
void unit_Data_operatorNotEqual(void);
void unit_Data_operatorLess(void);
void unit_Data_operatorLessEqual(void);
void unit_Data_today(void);
void unit_Data_daysInMonth(void);
void unit_Data_validTime(void);
void unit_Data_timeToMinutes(void);
void unit_Data_timestamp(void);
void unit_Data_now(void);

/** Executa todos os testes unitários de Data. */
void run_unit_tests_Data(void);

#endif
