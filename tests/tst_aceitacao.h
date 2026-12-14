#ifndef TST_ACEITACAO_H
#define TST_ACEITACAO_H

/**
 * \file tst_aceitacao.h
 * \brief Testes de ACEITAÇÃO no nível da GUI (QTest), escritos como cenários BDD.
 *
 * Cada teste monta a aplicação como o executável monta (dados SQLite -> negócio ->
 * janela, por injeção), usa a janela como o usuário usaria (digita, escolhe, clica) e
 * confere o que aparece na tela. O banco é um arquivo novo numa pasta temporária.
 */

#include <QObject>
#include <QString>
#include <QTemporaryDir>

#include "i_nucleo_urbanfix.h"

class IAcessoDados;
class MainWindow;

/** \brief Cenários de aceitação da interface gráfica. */
class TstAceitacao : public QObject {
    Q_OBJECT

private slots:
    /** Cria pasta temporária, banco, núcleo e janela antes de cada cenário. */
    void init();
    /** Libera janela, núcleo e banco depois de cada cenário. */
    void cleanup();

    // Funcionalidade: registrar ocorrências
    /** Cenário: cidadão registra uma ocorrência e ela aparece na tabela. */
    void cidadaoRegistraOcorrenciaEElaApareceNaTabela();
    /** Cenário: a ocorrência registrada continua lá depois de fechar e abrir o aplicativo. */
    void ocorrenciaContinuaNoBancoAoReabrirOAplicativo();
    /** Cenário: a regra de capacidade escolhida pela aplicação bloqueia o registro excedente. */
    void regraDeCapacidadeBloqueiaOcorrenciaExcedente();

    // Funcionalidade: ordens de serviço
    /** Cenário: a equipe de campo executa a OS e o histórico mostra a execução no SLA. */
    void equipeExecutaOSEHistoricoMostraConclusao();
    /** Cenário: um cidadão não consegue registrar execução de OS. */
    void cidadaoNaoConsegueExecutarOS();

    // Funcionalidade: sistemas (Composite)
    /** Cenário: a árvore de sistemas soma as ocorrências ativas de cada nível. */
    void arvoreDeSistemasSomaAsOcorrenciasAtivas();

    // Funcionalidade: administração
    /** Cenário: o administrador cadastra um usuário pela aba de usuários. */
    void administradorCadastraUsuario();

private:
    /** Cria banco, núcleo e janela sobre o arquivo informado. Entrada: arquivo. Saída: nenhuma. */
    void abrirAplicativo(const QString& arquivo);
    /** Libera janela, núcleo e banco (nessa ordem). Entradas: nenhuma. Saída: nenhuma. */
    void fecharAplicativo();
    /** Escolhe na caixa de sessão o primeiro usuário cujo texto contém o papel e troca a sessão. */
    void entrarComo(const QString& papel);
    /** Preenche o formulário de ocorrência e clica em Registrar. Entradas: título e endereço. */
    void registrarOcorrencia(const QString& titulo, const QString& endereco);
    /**
     * Fecha a próxima caixa de aviso que abrir e guarda o texto dela.
     * Entrada: onde guardar o texto do aviso. Saída: nenhuma.
     */
    void fecharProximoAviso(QString* texto);

    QTemporaryDir* pasta_ = nullptr;      ///< pasta do banco de teste
    IAcessoDados* dados_ = nullptr;       ///< componente de dados (SQLite)
    INucleoUrbanFix* nucleo_ = nullptr;   ///< componente de negócio
    MainWindow* janela_ = nullptr;        ///< componente de apresentação
    ConfiguracaoRegras regras_;           ///< regras injetadas no núcleo
};

#endif // TST_ACEITACAO_H
