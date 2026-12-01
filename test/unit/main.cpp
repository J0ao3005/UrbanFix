#ifndef MAIN_UNIT_TESTS
#define MAIN_UNIT_TESTS

#include <iostream>

#include "unit_tests.h"

/**
 * Executa os testes unitários.
 * Entradas: nenhuma.
 * Saída: 0 se todos passarem (se algum falhar, o assert encerra o programa antes).
 */
int main() {
    runUnitTests();
    std::cout << "\nTodos os testes unitarios passaram." << std::endl;
    return 0;
}

#endif
