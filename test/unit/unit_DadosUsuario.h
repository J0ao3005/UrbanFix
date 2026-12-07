#ifndef UNIT_DADOS_USUARIO
#define UNIT_DADOS_USUARIO

// Testes unitários da classe DadosUsuario (src/dominio/dados_usuario.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_DadosUsuario_constructor(void);
void unit_DadosUsuario_copyConstructor(void);
void unit_DadosUsuario_operatorAssign(void);
void unit_DadosUsuario_destructor(void);
void unit_DadosUsuario_name(void);
void unit_DadosUsuario_birth(void);
void unit_DadosUsuario_bond(void);
void unit_DadosUsuario_role(void);
void unit_DadosUsuario_teamId(void);

/** Executa todos os testes unitários de DadosUsuario. */
void run_unit_tests_DadosUsuario(void);

#endif
