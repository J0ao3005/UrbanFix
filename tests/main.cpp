/**
 * \file main.cpp
 * \brief Executa as duas suítes QTest: componentes e aceitação da GUI.
 */

#include <QApplication>
#include <QtTest>

#include "tst_aceitacao.h"
#include "tst_componentes.h"

/**
 * Roda as suítes em sequência.
 * Entradas: argumentos do QTest. Saída: 0 se todas passaram; senão, quantas falharam.
 */
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    int falhas = 0;
    {
        TstComponentes componentes;
        falhas += QTest::qExec(&componentes, argc, argv);
    }
    {
        TstAceitacao aceitacao;
        falhas += QTest::qExec(&aceitacao, argc, argv);
    }
    return falhas;
}
