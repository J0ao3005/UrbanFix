#ifndef URBANFIX_BDD_H
#define URBANFIX_BDD_H

/**
 * \file bdd.h
 * \brief Mini-framework de BDD (Behavior-Driven Development) para os testes funcionais.
 *
 * Os cenários ficam escritos em linguagem de negócio nos arquivos .feature (Gherkin, em
 * português) e são executados aqui, passo a passo, contra a API pública do componente.
 * Cada passo é impresso; um passo que falha interrompe o programa pelo assert, mostrando
 * em qual frase do cenário o comportamento divergiu.
 */

#include <iostream>
#include <string>

/** \brief Contadores e impressão dos passos BDD. */
class Bdd {
public:
    /** Abre uma funcionalidade. Entrada: nome (igual ao do arquivo .feature). Saída: nenhuma. */
    static void funcionalidade(const std::string& nome) {
        std::cout << "\nFuncionalidade: " << nome << std::endl;
    }
    /** Abre um cenário. Entrada: nome. Saída: nenhuma. */
    static void cenario(const std::string& nome) {
        std::cout << "  Cenario: " << nome << std::endl;
        ++cenarios();
    }
    /** Passo de contexto. Entrada: frase. Saída: nenhuma. */
    static void dado(const std::string& frase) { passo("Dado", frase); }
    /** Passo de ação. Entrada: frase. Saída: nenhuma. */
    static void quando(const std::string& frase) { passo("Quando", frase); }
    /** Passo de resultado. Entrada: frase. Saída: nenhuma. */
    static void entao(const std::string& frase) { passo("Entao", frase); }
    /** Continuação do passo anterior. Entrada: frase. Saída: nenhuma. */
    static void e(const std::string& frase) { passo("E", frase); }
    /** Fecha o cenário (todas as verificações passaram). Entradas: nenhuma. Saída: nenhuma. */
    static void aprovado() { std::cout << "    [ok]" << std::endl; }

    /** Entradas: nenhuma. Saída: total de cenários executados. */
    static int& cenarios() {
        static int total = 0;
        return total;
    }
    /** Entradas: nenhuma. Saída: total de passos executados. */
    static int& passos() {
        static int total = 0;
        return total;
    }

private:
    static void passo(const char* palavra, const std::string& frase) {
        std::cout << "    " << palavra << " " << frase << std::endl;
        ++passos();
    }
};

#endif
