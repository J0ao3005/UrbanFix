#ifndef UNIT_FABRICA_URBAN_FIX
#define UNIT_FABRICA_URBAN_FIX

// Testes unitários da classe FabricaUrbanFix (src/servicos/fabrica_urbanfix.h).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_FabricaUrbanFix_constructor(void);
void unit_FabricaUrbanFix_destructor(void);
void unit_FabricaUrbanFix_criarServicoUsuarios(void);
void unit_FabricaUrbanFix_criarServicoOcorrencias(void);
void unit_FabricaUrbanFix_criarServicoOrdensServico(void);
void unit_FabricaUrbanFix_criarRegraCapacidadeEquipe(void);
void unit_FabricaUrbanFix_quantidadeObjetos(void);

/** Executa todos os testes unitários de FabricaUrbanFix. */
void run_unit_tests_FabricaUrbanFix(void);

#endif
