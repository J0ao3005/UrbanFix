#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QString>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , nucleo(criarNucleoUrbanFix())
{
    ui->setupUi(this);
    connect(ui->botaoAtualizar, &QPushButton::clicked, this, &MainWindow::atualizarDadosNucleo);
    atualizarDadosNucleo();
}

MainWindow::~MainWindow() {
    destruirNucleoUrbanFix(nucleo);
    delete ui;
}

void MainWindow::atualizarDadosNucleo() {
    if (!nucleo) {
        ui->labelStatusNucleo->setText("Erro: falha ao inicializar UrbanFixCore.dll");
        ui->labelTotalOcorrencias->setText("Total de ocorrências: N/A");
        return;
    }

    ui->labelStatusNucleo->setText(QString::fromStdString(nucleo->versaoNucleo()));
    ui->labelTotalOcorrencias->setText(
        QString("Total de ocorrências: %1").arg(nucleo->totalOcorrencias())
    );
}