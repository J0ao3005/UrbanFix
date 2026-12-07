#ifndef UNIT_I_SERVICO_USUARIOS
#define UNIT_I_SERVICO_USUARIOS

// Testes unitários da classe IServicoUsuarios (src/api/i_servico_usuarios.h, interface).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_IServicoUsuarios_constructor(void);
void unit_IServicoUsuarios_destructor(void);
void unit_IServicoUsuarios_registrar(void);
void unit_IServicoUsuarios_add(void);

/** Executa todos os testes unitários de IServicoUsuarios. */
void run_unit_tests_IServicoUsuarios(void);

#endif
