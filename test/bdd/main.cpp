/**
 * \file main.cpp
 * \brief Executa todos os cenários BDD funcionais (make bdd).
 */

#include <iostream>

#include "bdd.h"
#include "cenarios.h"

/** Entradas: nenhuma. Saída: 0 se todos os cenários passaram (um assert aborta antes). */
int main() {
    funcionalidadeRegistroOcorrencias();
    funcionalidadeOrdensServico();
    funcionalidadeSistemas();
    funcionalidadePersistencia();

    std::cout << "\n" << Bdd::cenarios() << " cenarios (" << Bdd::passos()
              << " passos) aprovados." << std::endl;
    std::cout << "Todos os cenarios BDD passaram." << std::endl;
    return 0;
}
