#ifndef UNIT_I_FABRICA_URBAN_FIX
#define UNIT_I_FABRICA_URBAN_FIX

// Testes unitários da classe IFabricaUrbanFix (src/api/i_fabrica_urbanfix.h, interface).
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_IFabricaUrbanFix_constructor(void);
void unit_IFabricaUrbanFix_destructor(void);
void unit_IFabricaUrbanFix_criarServicoUsuarios(void);
void unit_IFabricaUrbanFix_criarServicoOcorrencias(void);
void unit_IFabricaUrbanFix_criarServicoOrdensServico(void);
void unit_IFabricaUrbanFix_criarRegraCapacidadeEquipe(void);
void unit_IFabricaUrbanFix_quantidadeObjetos(void);

/** Executa todos os testes unitários de IFabricaUrbanFix. */
void run_unit_tests_IFabricaUrbanFix(void);

#endif
