#ifndef UNIT_TESTS
#define UNIT_TESTS

// Testes unitários das funções de ESCOPO GLOBAL do produto:
//   src/dominio/utilitarios.h     - verificações de domínio compartilhadas
//   src/servicos/fabrica.h        - fabricação das classes concretas da camada de serviços
//   src/api/i_fabrica_urbanfix.h  - criarFabricaUrbanFix(), entrada do componente (Sprint 7)
//   src/persistencia/i_repositorio.h - repositorio(), acesso ao armazenamento
//   src/persistencia/conversor_registros.h - conversão entidade <-> registro do banco (Sprint 10)
// Cada função de teste tem o nome "unit_" + nome da função testada.
// Todas as funções: Entradas: nenhuma. Saída: nenhuma (assert interrompe se falhar).

void unit_aparar(void);
void unit_textoParaData(void);
void unit_dentroDoPeriodo(void);
void unit_visaoTotal(void);
void unit_papelCadastravel(void);
void unit_papelComEquipe(void);
void unit_porteValido(void);
void unit_situacaoExecucaoValida(void);
void unit_repositorio(void);
void unit_criarServicoUsuarios(void);
void unit_criarServicoOcorrencias(void);
void unit_criarServicoOrdensServico(void);
void unit_criarRegraCapacidadeEquipe(void);
void unit_criarFabricaUrbanFix(void);
void unit_dataParaRegistro(void);
void unit_registroParaData(void);
void unit_paraRegistro(void);
void unit_paraUsuario(void);
void unit_paraOcorrencia(void);
void unit_paraExecucao(void);
void unit_paraPendencia(void);
void unit_paraAlerta(void);

/** Executa todos os testes unitários das funções globais. */
void run_unit_tests_globals(void);

#endif
