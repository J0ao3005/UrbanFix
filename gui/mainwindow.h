#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "i_nucleo_urbanfix.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    INucleoUrbanFix* nucleoInstancia() const { return nucleo_; }
    int sessaoAtual() const { return idSessaoAtual_; }

public slots:
    void recarregarTudo();
    void onTrocarSessao();
    void onRegistrarUsuario();
    void onRegistrarOcorrencia();
    void onAtualizarOcorrencias();
    void onRegistrarExecucaoOS();
    void onGerarAlertasSLA();
    void onAtualizarOS();

private:
    void carregarComboUsuarios();
    void atualizarTabelaUsuarios();

    Ui::MainWindow *ui;
    INucleoUrbanFix *nucleo_;
    int idSessaoAtual_;
    int idUsuarioAtual_;
};

#endif // MAINWINDOW_H