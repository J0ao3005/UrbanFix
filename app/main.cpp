/**
 * \file main.cpp
 * \brief Ponto de entrada do executável UrbanFix (exe + 3 DLLs).
 *
 * Uso: UrbanFix [arquivo.db]   (padrão: urbanfix.db na pasta do executável)
 */

#include <QApplication>
#include <QDir>

#include "aplicacao_urbanfix.h"

/**
 * Cria o QApplication e entrega o controle ao framework.
 * Entradas: argumentos da linha de comando (opcional: arquivo do banco).
 * Saída: código de saída da aplicação.
 */
int main(int argc, char *argv[]) {
    QApplication qt(argc, argv);

    const QString banco = (argc > 1)
        ? QString::fromLocal8Bit(argv[1])
        : QDir(QCoreApplication::applicationDirPath()).filePath("urbanfix.db");

    AplicacaoUrbanFix aplicacao(banco.toStdString());
    return aplicacao.executar();
}
