#ifndef MAIN_FUNCIONAL_TESTS
#define MAIN_FUNCIONAL_TESTS

#include <iostream>

#include "funcional_tests.h"
#include "../../src/repositorio.h"
#include "../../src/servico_usuarios.h"
#include "../../src/servico_ocorrencias.h"
#include "../../src/servico_ordens_servico.h"

/**
 * Executa os testes funcionais (regressivos).
 * Entradas: nenhuma.
 * Saída: 0 se todos passarem (se algum falhar, o assert encerra o programa antes).
 */
int main() {
    cadastroFuncionalTest();
    atendimentoFuncionalTest();
    complexFuncionalTest();
    std::cout << "\nTodos os testes funcionais passaram." << std::endl;
    return 0;
}

#endif
