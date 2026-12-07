#ifndef UNIT_USUARIO
#define UNIT_USUARIO

// Testes unitários da classe Usuario (src/dominio/usuario.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_Usuario_constructor(void);
void unit_Usuario_copyConstructor(void);
void unit_Usuario_operatorAssign(void);
void unit_Usuario_destructor(void);
void unit_Usuario_id(void);
void unit_Usuario_details(void);
void unit_Usuario_name(void);
void unit_Usuario_role(void);
void unit_Usuario_teamId(void);

/** Executa todos os testes unitários de Usuario. */
void run_unit_tests_Usuario(void);

#endif
