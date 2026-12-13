#ifndef UNIT_HANDLEBODY
#define UNIT_HANDLEBODY

// Testes unitários do uso do idioma Handle-Body (template Handle<T> e classe Body, em
// src/dominio/handle_body.h, mais as funções de apoio de handle_body_apoio.h).
// Seguem o roteiro do main.cpp do professor: contam corpos criados e destruídos, copiam e
// atribuem handles (inclusive a auto-atribuição) e usam blocos {} para forçar os destrutores.
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

// ---- o template (com um corpo de teste que conta criações e destruições)
void unit_HandleBody_constructor(void);
void unit_HandleBody_copyConstructor(void);
void unit_HandleBody_operatorAssign(void);
void unit_HandleBody_destructor(void);
void unit_HandleBody_trocarCorpo(void);
void unit_HandleBody_separarCorpo(void);

// ---- as classes do UrbanFix que o aplicam
void unit_HandleBody_valoresImutaveis(void);
void unit_HandleBody_sessao(void);
void unit_HandleBody_copyOnWriteExecucaoOS(void);
void unit_HandleBody_copyOnWritePendenciaSLA(void);
void unit_HandleBody_copyOnWriteColecao(void);
void unit_HandleBody_copyOnWriteIterador(void);
void unit_HandleBody_colecaoItens(void);
void unit_HandleBody_repositorio(void);
void unit_HandleBody_servicos(void);

// ---- o exemplo System / SystemHandle do professor, feito com o template
void unit_HandleBody_system(void);

/** Executa todos os testes unitários do uso do Handle-Body. */
void run_unit_tests_HandleBody(void);

#endif
