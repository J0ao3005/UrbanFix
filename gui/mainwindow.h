#ifndef MAINWINDOW_H
#define MAINWINDOW_H

/**
 * \file mainwindow.h
 * \brief Janela principal do UrbanFix (componente de APRESENTAÇÃO, DLL UrbanFixGUI).
 *
 * A janela foi desenhada no Qt Designer (mainwindow.ui). Ela não cria nem conhece a
 * classe concreta do núcleo de negócio: recebe a fachada INucleoUrbanFix por INJEÇÃO
 * no construtor e só conversa com ela.
 */

#include <QMainWindow>

#include "i_nucleo_urbanfix.h"
#include "janela_principal.h"
#include "urbanfix_gui_global.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * \brief Janela principal: sessão, ocorrências, ordens de serviço, usuários e a árvore
 * de sistemas (Composite).
 */
class URBANFIX_GUI_EXPORT MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * Monta a janela e abre a sessão do primeiro Cidadão.
     * Entradas:
     *   nucleo - fachada do negócio INJETADA (não pertence à janela e precisa viver mais que ela)
     *   parent - janela pai do Qt (opcional)
     */
    explicit MainWindow(INucleoUrbanFix* nucleo, QWidget *parent = nullptr);

    /** Libera os widgets (o núcleo não é destruído aqui). Entradas: nenhuma. Saída: nenhuma. */
    ~MainWindow() override;

    /** Entradas: nenhuma. Saída: o núcleo injetado. */
    INucleoUrbanFix* nucleoInstancia() const { return nucleo_; }

    /** Entradas: nenhuma. Saída: id da sessão aberta na janela. */
    int sessaoAtual() const { return idSessaoAtual_; }

public slots:
    /** Recarrega todas as abas a partir do núcleo. */
    void recarregarTudo();
    /** Abre a sessão do usuário escolhido na caixa de seleção. */
    void onTrocarSessao();
    /** Cadastra o usuário do formulário (sessão de Administrador). */
    void onRegistrarUsuario();
    /** Registra a ocorrência do formulário (sessão de Cidadão). */
    void onRegistrarOcorrencia();
    /** Recarrega a tabela de ocorrências com o filtro de situação. */
    void onAtualizarOcorrencias();
    /** Registra a execução da OS do formulário (sessão da Equipe de Campo). */
    void onRegistrarExecucaoOS();
    /** Roda a rotina de pendências e alertas de SLA. */
    void onGerarAlertasSLA();
    /** Recarrega histórico de OS, percentual de SLA e alertas. */
    void onAtualizarOS();
    /** Recarrega a árvore de sistemas (Composite). */
    void onAtualizarSistemas();

private:
    /** Preenche a caixa de usuários para troca de sessão. */
    void carregarComboUsuarios();
    /** Preenche a tabela de usuários. */
    void atualizarTabelaUsuarios();

    Ui::MainWindow *ui;        ///< widgets gerados a partir do mainwindow.ui
    INucleoUrbanFix *nucleo_;  ///< núcleo injetado (não pertence à janela)
    int idSessaoAtual_;        ///< sessão aberta
    int idUsuarioAtual_;       ///< usuário da sessão
};

#endif // MAINWINDOW_H
