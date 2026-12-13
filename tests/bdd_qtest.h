#ifndef URBANFIX_BDD_QTEST_H
#define URBANFIX_BDD_QTEST_H

/**
 * \file bdd_qtest.h
 * \brief Passos BDD (Dado / Quando / Então) para os testes QTest.
 *
 * Cada passo escreve a frase na saída do teste, então a execução mostra o cenário
 * escrito em linguagem de negócio ao lado do resultado (PASS/FAIL) do QTest.
 */

#include <QtGlobal>

/** Escreve o nome do cenário. Entrada: frase. Saída: nenhuma. */
inline void cenario(const char* frase) { qInfo("Cenario: %s", frase); }
/** Escreve um passo "Dado" (contexto). Entrada: frase. Saída: nenhuma. */
inline void dado(const char* frase) { qInfo("  Dado %s", frase); }
/** Escreve um passo "Quando" (ação). Entrada: frase. Saída: nenhuma. */
inline void quando(const char* frase) { qInfo("  Quando %s", frase); }
/** Escreve um passo "Entao" (resultado esperado). Entrada: frase. Saída: nenhuma. */
inline void entao(const char* frase) { qInfo("  Entao %s", frase); }
/** Escreve um passo "E" (continuação do passo anterior). Entrada: frase. Saída: nenhuma. */
inline void e(const char* frase) { qInfo("  E %s", frase); }

#endif // URBANFIX_BDD_QTEST_H
