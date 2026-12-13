#ifndef TST_COMPONENTES_H
#define TST_COMPONENTES_H

/**
 * \file tst_componentes.h
 * \brief Testes dos componentes (DLLs) e do framework, sem a GUI.
 */

#include <QObject>

/** \brief Testes de integração das DLLs de dados e de negócio e da inversão de controle. */
class TstComponentes : public QObject {
    Q_OBJECT

private slots:
    /** Data Mappers do SQLite: inserir, recusar chave repetida, atualizar, listar e reabrir. */
    void dadosSqliteGravaELeComDataMappers();
    /** O singleton de conexão recusa um segundo arquivo enquanto o primeiro está em uso. */
    void conexaoUnicaRecusaOutroArquivo();
    /** Núcleo com o banco injetado: registra, executa OS e relê tudo do banco. */
    void nucleoComBancoInjetadoPersiste();
    /** Núcleo criado sem banco funciona só em memória, com as regras padrão. */
    void nucleoSemBancoFuncionaEmMemoria();
    /** Handle-Body na fachada (Sprint 8): cada handle tem o seu corpo. */
    void handleBodyCicloDeVidaDaFachada();
    /** O framework chama os ganchos na ordem dele e injeta as regras da política. */
    void frameworkControlaOFluxoEInjetaAPolitica();
    /** A política padrão do framework tem os valores do DER. */
    void politicaPadraoTemOsValoresDoDER();
};

#endif // TST_COMPONENTES_H
