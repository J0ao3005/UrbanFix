/**
 * \file mainwindow.cpp
 * \brief Comportamento da janela principal (componente de apresentação).
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <vector>

#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QTreeWidgetItem>

namespace {

/** Entrada: núcleo. Saída: texto do rótulo de status (versão + onde os dados estão). */
QString textoStatus(const INucleoUrbanFix& nucleo) {
    return QString("%1 | %2")
        .arg(QString::fromStdString(nucleo.versaoNucleo()))
        .arg(QString::fromStdString(nucleo.descricaoArmazenamento()));
}

}  // namespace

// O núcleo chega pronto (injetado): a janela não cria o negócio nem os dados.
MainWindow::MainWindow(INucleoUrbanFix* nucleo, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , nucleo_(nucleo)
    , idSessaoAtual_(0)
    , idUsuarioAtual_(0)
{
    ui->setupUi(this);

    ui->tabelaOcorrencias->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tabelaHistoricoOS->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tabelaUsuarios->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->arvoreSistemas->header()->setSectionResizeMode(0, QHeaderView::Stretch);

    connect(ui->btnTrocarSessao, &QPushButton::clicked, this, &MainWindow::onTrocarSessao);
    connect(ui->btnCadastrarUsuario, &QPushButton::clicked, this, &MainWindow::onRegistrarUsuario);
    connect(ui->btnRegistrarOcorrencia, &QPushButton::clicked, this, &MainWindow::onRegistrarOcorrencia);
    connect(ui->btnAtualizarOcorrencias, &QPushButton::clicked, this, &MainWindow::onAtualizarOcorrencias);
    connect(ui->btnRegistrarExecucaoOS, &QPushButton::clicked, this, &MainWindow::onRegistrarExecucaoOS);
    connect(ui->btnGerarAlertas, &QPushButton::clicked, this, &MainWindow::onGerarAlertasSLA);
    connect(ui->btnAtualizarOS, &QPushButton::clicked, this, &MainWindow::onAtualizarOS);
    connect(ui->btnAtualizarSistemas, &QPushButton::clicked, this, &MainWindow::onAtualizarSistemas);

    if (nucleo_) {
        carregarComboUsuarios();
        // Inicia logado como Joao Cidadao (ou o primeiro usuario disponivel)
        const auto usuarios = nucleo_->listarUsuarios();
        for (int i = 0; i < static_cast<int>(usuarios.size()); ++i) {
            if (usuarios[i].papel == "Cidadao") {
                ui->comboSessaoUsuario->setCurrentIndex(i);
                break;
            }
        }
        onTrocarSessao();
    }
}

// O núcleo pertence a quem o injetou (o framework); a janela só libera os widgets.
MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::carregarComboUsuarios() {
    if (!nucleo_) return;

    const int idAnterior = ui->comboSessaoUsuario->currentData().toInt();
    ui->comboSessaoUsuario->clear();

    const auto usuarios = nucleo_->listarUsuarios();
    int indiceSelecionar = 0;
    for (int i = 0; i < static_cast<int>(usuarios.size()); ++i) {
        const auto& u = usuarios[i];
        const QString rotulo = QString("[%1] %2 (%3%4)")
            .arg(u.id)
            .arg(QString::fromStdString(u.nome))
            .arg(QString::fromStdString(u.papel))
            .arg(u.idEquipe > 0 ? QString(" - Eq.%1").arg(u.idEquipe) : "");
        ui->comboSessaoUsuario->addItem(rotulo, u.id);
        if (u.id == idAnterior) {
            indiceSelecionar = i;
        }
    }
    if (ui->comboSessaoUsuario->count() > 0) {
        ui->comboSessaoUsuario->setCurrentIndex(indiceSelecionar);
    }
}

void MainWindow::onTrocarSessao() {
    if (!nucleo_ || ui->comboSessaoUsuario->count() == 0) return;

    const int idUsuario = ui->comboSessaoUsuario->currentData().toInt();
    const int novaSessao = nucleo_->abrirSessao(idUsuario);
    if (novaSessao <= 0) {
        QMessageBox::warning(this, "Sessao", "Nao foi possivel abrir sessao para o usuario selecionado.");
        return;
    }

    idUsuarioAtual_ = idUsuario;
    idSessaoAtual_ = novaSessao;
    ui->labelUsuarioAtual->setText(
        QString("Sessao #%1: %2").arg(idSessaoAtual_).arg(ui->comboSessaoUsuario->currentText()));
    recarregarTudo();
}

void MainWindow::recarregarTudo() {
    if (!nucleo_) return;
    ui->labelStatusNucleo->setText(textoStatus(*nucleo_));
    atualizarTabelaUsuarios();
    onAtualizarOcorrencias();
    onAtualizarOS();
    onAtualizarSistemas();
}

void MainWindow::atualizarTabelaUsuarios() {
    if (!nucleo_) return;
    const auto usuarios = nucleo_->listarUsuarios();
    ui->tabelaUsuarios->setRowCount(static_cast<int>(usuarios.size()));

    for (int r = 0; r < static_cast<int>(usuarios.size()); ++r) {
        const auto& u = usuarios[r];
        ui->tabelaUsuarios->setItem(r, 0, new QTableWidgetItem(QString::number(u.id)));
        ui->tabelaUsuarios->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(u.nome)));
        ui->tabelaUsuarios->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(u.dataNascimento)));
        ui->tabelaUsuarios->setItem(r, 3, new QTableWidgetItem(QString::fromStdString(u.vinculo)));
        const QString papelEq = u.idEquipe > 0
            ? QString("%1 (Equipe %2)").arg(QString::fromStdString(u.papel)).arg(u.idEquipe)
            : QString::fromStdString(u.papel);
        ui->tabelaUsuarios->setItem(r, 4, new QTableWidgetItem(papelEq));
    }
}

void MainWindow::onRegistrarUsuario() {
    if (!nucleo_) return;

    DtoDadosUsuario dados;
    dados.nome = ui->inputUsrNome->text().toStdString();
    dados.dataNascimento = ui->inputUsrNascimento->text().toStdString();
    dados.vinculo = ui->inputUsrVinculo->text().toStdString();
    dados.papel = ui->comboUsrPapel->currentText().toStdString();
    dados.idEquipe = ui->spinUsrEquipe->value();

    DtoUsuario criado;
    if (!nucleo_->registrarUsuario(dados, criado, idSessaoAtual_)) {
        QMessageBox::warning(
            this,
            "Cadastro de Usuario",
            "Falha ao cadastrar usuario. Verifique:\n"
            "- Sessao atual deve ser de Administrador;\n"
            "- Nome, nascimento (dd/mm/aaaa) e vinculo validos;\n"
            "- Equipe = 0 para Cidadao e > 0 para Equipe/Gestor.");
        return;
    }

    ui->inputUsrNome->clear();
    carregarComboUsuarios();
    recarregarTudo();
    ui->statusbar->showMessage(
        QString("Usuario #%1 (%2) cadastrado com sucesso.")
            .arg(criado.id)
            .arg(QString::fromStdString(criado.nome)),
        5000);
}

void MainWindow::onRegistrarOcorrencia() {
    if (!nucleo_) return;

    DtoDadosOcorrencia dados;
    dados.titulo = ui->inputOcTitulo->text().toStdString();
    dados.data = ui->inputOcData->text().toStdString();
    dados.horario = ui->inputOcHorario->text().toStdString();
    dados.endereco = ui->inputOcEndereco->text().toStdString();
    dados.foto = ui->inputOcFoto->text().toStdString();
    dados.categoria = ui->comboOcCategoria->currentText().toStdString();
    dados.porte = ui->comboOcPorte->currentText().toStdString();
    dados.idEquipe = ui->spinOcEquipe->value();

    DtoOcorrencia criada;
    if (!nucleo_->registrarOcorrencia(dados, criada, idSessaoAtual_)) {
        const ConfiguracaoRegras regras = nucleo_->regras();  // regras escolhidas pela aplicação
        QMessageBox::warning(
            this,
            "Registro de Ocorrencia",
            QString("Falha ao registrar ocorrencia. Verifique:\n"
                    "- Sessao atual deve ser de Cidadao;\n"
                    "- Campos obrigatorios preenchidos e equipe existente;\n"
                    "- Nao haver ocorrencia ativa no mesmo endereco/categoria;\n"
                    "- Limite de capacidade da equipe (%1 ativas / %2 Pesado por dia).")
                .arg(regras.maxAtivasPorEquipe)
                .arg(regras.maxPesadosPorDia));
        return;
    }

    ui->inputOcTitulo->clear();
    ui->inputOcEndereco->clear();
    ui->spinOsProtocolo->setValue(criada.protocolo);
    recarregarTudo();
    ui->statusbar->showMessage(
        QString("Ocorrencia registrada! Protocolo #%1").arg(criada.protocolo), 5000);
}

void MainWindow::onAtualizarOcorrencias() {
    if (!nucleo_) return;

    const QString filtroSit = ui->comboFiltroSituacaoOc->currentText();
    const std::string sit = (filtroSit == "Todas") ? "" : filtroSit.toStdString();

    const auto lista = nucleo_->consultarOcorrencias("", "", sit, 0, idSessaoAtual_);
    ui->tabelaOcorrencias->setRowCount(static_cast<int>(lista.size()));

    for (int r = 0; r < static_cast<int>(lista.size()); ++r) {
        const auto& o = lista[r];
        ui->tabelaOcorrencias->setItem(r, 0, new QTableWidgetItem(QString::number(o.protocolo)));
        ui->tabelaOcorrencias->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(o.titulo)));
        ui->tabelaOcorrencias->setItem(
            r, 2, new QTableWidgetItem(QString("%1 %2")
                .arg(QString::fromStdString(o.data))
                .arg(QString::fromStdString(o.horario))));
        ui->tabelaOcorrencias->setItem(r, 4, new QTableWidgetItem(QString::fromStdString(o.categoria)));
        ui->tabelaOcorrencias->setItem(r, 3, new QTableWidgetItem(QString::fromStdString(o.endereco)));
        ui->tabelaOcorrencias->setItem(r, 5, new QTableWidgetItem(QString::fromStdString(o.porte)));
        ui->tabelaOcorrencias->setItem(r, 6, new QTableWidgetItem(QString::number(o.idEquipe)));
        ui->tabelaOcorrencias->setItem(r, 7, new QTableWidgetItem(QString::fromStdString(o.situacao)));
    }
    ui->labelStatusNucleo->setText(textoStatus(*nucleo_));
}

void MainWindow::onRegistrarExecucaoOS() {
    if (!nucleo_) return;

    const int protocolo = ui->spinOsProtocolo->value();
    DtoExecucaoOS exec;
    exec.protocoloOcorrencia = protocolo;
    exec.situacao = ui->comboOsSituacao->currentText().toStdString();
    exec.foto = ui->inputOsFoto->text().toStdString();
    exec.dataReparo = ui->inputOsData->text().toStdString();
    exec.horarioReparo = ui->inputOsHorario->text().toStdString();

    if (!nucleo_->registrarExecucaoOS(protocolo, exec, idSessaoAtual_)) {
        QMessageBox::warning(
            this,
            "Execucao de OS",
            "Falha ao registrar execucao. Verifique:\n"
            "- Sessao atual deve ser da Equipe de Campo da ocorrencia;\n"
            "- Protocolo existente e com situacao 'Confirmada';\n"
            "- Foto de comprovacao preenchida.");
        return;
    }

    recarregarTudo();
    ui->statusbar->showMessage(
        QString("Execucao da OS #%1 registrada com sucesso.").arg(protocolo), 5000);
}

void MainWindow::onGerarAlertasSLA() {
    if (!nucleo_) return;

    const int sessaoSis = nucleo_->abrirSessaoSistema();
    if (sessaoSis <= 0 || !nucleo_->gerarAlertasPendencia(sessaoSis)) {
        QMessageBox::warning(this, "Alertas SLA", "Nao foi possivel executar a rotina de alertas.");
        return;
    }

    onAtualizarOS();
    ui->statusbar->showMessage("Rotina de pendencias e alertas de SLA executada.", 5000);
}

void MainWindow::onAtualizarOS() {
    if (!nucleo_) return;

    const auto historico = nucleo_->consultarHistoricoOS("", "", 0, 0, idSessaoAtual_);
    ui->tabelaHistoricoOS->setRowCount(static_cast<int>(historico.size()));

    for (int r = 0; r < static_cast<int>(historico.size()); ++r) {
        const auto& h = historico[r];
        ui->tabelaHistoricoOS->setItem(r, 0, new QTableWidgetItem(QString::number(h.protocoloOcorrencia)));
        ui->tabelaHistoricoOS->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(h.situacao)));
        ui->tabelaHistoricoOS->setItem(r, 2, new QTableWidgetItem(QString::number(h.idEquipe)));
        ui->tabelaHistoricoOS->setItem(
            r, 3, new QTableWidgetItem(QString("%1 %2")
                .arg(QString::fromStdString(h.dataReparo))
                .arg(QString::fromStdString(h.horarioReparo)).trimmed()));
        ui->tabelaHistoricoOS->setItem(r, 4, new QTableWidgetItem(QString::fromStdString(h.foto)));
    }

    double perc = 0.0;
    if (nucleo_->percentualSLA("", "", 0, 0, perc, idSessaoAtual_)) {
        ui->labelResumoSLA->setText(QString("Cumprimento de SLA (<= %1h): %2%")
                                        .arg(nucleo_->regras().prazoSlaHoras)
                                        .arg(perc, 0, 'f', 1));
    } else {
        ui->labelResumoSLA->setText(QString("Cumprimento de SLA (<= %1h): sem execucoes no escopo atual")
                                        .arg(nucleo_->regras().prazoSlaHoras));
    }

    ui->listaAlertas->clear();
    const auto alertas = nucleo_->consultarAlertas(idSessaoAtual_);
    for (const auto& a : alertas) {
        ui->listaAlertas->addItem(QString::fromStdString(a.descricao));
    }
}

// Monta a árvore a partir da lista em pré-ordem: cada nó fica embaixo do último nó do
// nível anterior.
void MainWindow::onAtualizarSistemas() {
    if (!nucleo_) return;

    ui->arvoreSistemas->clear();
    std::vector<QTreeWidgetItem*> ultimoPorNivel;
    const auto nos = nucleo_->consultarSistemas();
    for (const auto& no : nos) {
        QTreeWidgetItem* item = nullptr;
        if (no.nivel == 0 || ultimoPorNivel.size() < static_cast<size_t>(no.nivel)) {
            item = new QTreeWidgetItem(ui->arvoreSistemas);
        } else {
            item = new QTreeWidgetItem(ultimoPorNivel[no.nivel - 1]);
        }
        item->setText(0, QString::fromStdString(no.nome) + (no.composto ? " (composto)" : ""));
        item->setText(1, QString::number(no.ocorrenciasAtivas));

        ultimoPorNivel.resize(no.nivel + 1);
        ultimoPorNivel[no.nivel] = item;
    }
    ui->arvoreSistemas->expandAll();
}

QMainWindow* criarJanelaPrincipal(INucleoUrbanFix& nucleo) {
    return new MainWindow(&nucleo);
}
