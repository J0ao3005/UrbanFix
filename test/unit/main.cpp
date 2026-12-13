// UrbanFix - testes unitários (Sprints 6 e 7).
// Inclui o cabeçalho de testes de cada classe do produto e o das funções globais e
// invoca o "run_unit_tests_..." de cada um. Se um assert falhar, o programa é
// interrompido indicando o arquivo e a linha do teste.

#include <iostream>

#include "unit_tests.h"

// valores e entidades do domínio
#include "unit_Data.h"
#include "unit_DadosUsuario.h"
#include "unit_Usuario.h"
#include "unit_Sessao.h"
#include "unit_DadosOcorrencia.h"
#include "unit_Ocorrencia.h"
#include "unit_ExecucaoOS.h"
#include "unit_PendenciaSLA.h"
#include "unit_Alerta.h"
#include "unit_FiltroOcorrencia.h"
#include "unit_FiltroHistorico.h"
#include "unit_FiltroAlerta.h"
#include "unit_Colecao.h"
#include "unit_Iterador.h"

// interfaces da API e pontos de extensão
#include "unit_Regra.h"
#include "unit_Consulta.h"
#include "unit_IRepositorio.h"
#include "unit_IServico.h"
#include "unit_IServicoUsuarios.h"
#include "unit_IServicoOcorrencias.h"
#include "unit_IServicoOrdensServico.h"
#include "unit_IFabricaUrbanFix.h"

// classes concretas
#include "unit_RegraCapacidadeEquipe.h"
#include "unit_Repositorio.h"
#include "unit_Servico.h"
#include "unit_ServicoUsuarios.h"
#include "unit_ServicoOcorrencias.h"
#include "unit_ServicoOrdensServico.h"
#include "unit_FabricaUrbanFix.h"

// uso do idioma Handle-Body (template Handle<T> / Body)
#include "unit_HandleBody.h"

// padrão Composite (Sprint 9)
#include "unit_Composite.h"

/**
 * Executa todos os testes unitários.
 * Entradas: nenhuma.
 * Saída: 0 se todos passarem (se algum falhar, o assert encerra o programa antes).
 */
int main() {
    std::cout << "Testes unitarios" << std::endl;

    run_unit_tests_globals();

    run_unit_tests_Data();
    run_unit_tests_DadosUsuario();
    run_unit_tests_Usuario();
    run_unit_tests_Sessao();
    run_unit_tests_DadosOcorrencia();
    run_unit_tests_Ocorrencia();
    run_unit_tests_ExecucaoOS();
    run_unit_tests_PendenciaSLA();
    run_unit_tests_Alerta();
    run_unit_tests_FiltroOcorrencia();
    run_unit_tests_FiltroHistorico();
    run_unit_tests_FiltroAlerta();
    run_unit_tests_Colecao();
    run_unit_tests_Iterador();

    run_unit_tests_Regra();
    run_unit_tests_Consulta();
    run_unit_tests_IRepositorio();
    run_unit_tests_IServico();
    run_unit_tests_IServicoUsuarios();
    run_unit_tests_IServicoOcorrencias();
    run_unit_tests_IServicoOrdensServico();
    run_unit_tests_IFabricaUrbanFix();

    run_unit_tests_RegraCapacidadeEquipe();
    run_unit_tests_Repositorio();
    run_unit_tests_Servico();
    run_unit_tests_ServicoUsuarios();
    run_unit_tests_ServicoOcorrencias();
    run_unit_tests_ServicoOrdensServico();
    run_unit_tests_FabricaUrbanFix();

    run_unit_tests_HandleBody();
    run_unit_tests_Composite();

    std::cout << "\nTodos os testes unitarios passaram." << std::endl;
    return 0;
}
