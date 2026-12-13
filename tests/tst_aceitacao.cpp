/**
 * \file tst_aceitacao.cpp
 * \brief Cenários BDD de aceitação executados na GUI com QTest.
 */

#include "tst_aceitacao.h"

#include <QApplication>
#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStatusBar>
#include <QTableWidget>
#include <QTimer>
#include <QTreeWidget>
#include <QtTest>

#include "bdd_qtest.h"
#include "fabrica_acesso_dados.h"
#include "mainwindow.h"

namespace {

/** Entradas: janela e nome do objeto. Saída: o widget (falha o teste se não existir). */
template <class W>
W* widget(QWidget* janela, const char* nome) {
    W* w = janela->findChild<W*>(nome);
    if (!w) qFatal("widget nao encontrado: %s", nome);
    return w;
}

/** Entrada: botão. Saída: nenhuma (clica com o botão esquerdo, como o usuário). */
void clicar(QPushButton* botao) { QTest::mouseClick(botao, Qt::LeftButton); }

/** Entradas: campo e texto. Saída: nenhuma (apaga e digita o texto, tecla por tecla). */
void digitar(QLineEdit* campo, const QString& texto) {
    campo->clear();
    QTest::keyClicks(campo, texto);
}

}  // namespace

// ------------------------------------------------------------------ montagem

void TstAceitacao::init() {
    pasta_ = new QTemporaryDir();
    QVERIFY(pasta_->isValid());
    regras_ = ConfiguracaoRegras();
    abrirAplicativo(pasta_->filePath("aceitacao.db"));
}

void TstAceitacao::cleanup() {
    fecharAplicativo();
    delete pasta_;
    pasta_ = nullptr;
}

// Mesma montagem do executável: dados -> núcleo (injetado) -> janela (injetada).
void TstAceitacao::abrirAplicativo(const QString& arquivo) {
    dados_ = criarAcessoDadosSqlite(arquivo.toLocal8Bit().constData());
    QVERIFY(dados_ != nullptr && dados_->pronto());
    nucleo_ = criarNucleoUrbanFixCom(dados_, &regras_);
    QVERIFY(nucleo_ != nullptr);
    nucleo_->inicializarDadosIniciais();
    janela_ = new MainWindow(nucleo_);
    janela_->show();
    QVERIFY(QTest::qWaitForWindowExposed(janela_));
}

void TstAceitacao::fecharAplicativo() {
    delete janela_;
    janela_ = nullptr;
    destruirNucleoUrbanFix(nucleo_);
    nucleo_ = nullptr;
    destruirAcessoDados(dados_);
    dados_ = nullptr;
}

void TstAceitacao::entrarComo(const QString& papel) {
    auto* combo = widget<QComboBox>(janela_, "comboSessaoUsuario");
    for (int i = 0; i < combo->count(); ++i) {
        if (combo->itemText(i).contains(papel)) {
            combo->setCurrentIndex(i);
            clicar(widget<QPushButton>(janela_, "btnTrocarSessao"));
            return;
        }
    }
    QFAIL(qPrintable("nenhum usuario com o papel " + papel));
}

void TstAceitacao::registrarOcorrencia(const QString& titulo, const QString& endereco) {
    digitar(widget<QLineEdit>(janela_, "inputOcTitulo"), titulo);
    digitar(widget<QLineEdit>(janela_, "inputOcEndereco"), endereco);
    clicar(widget<QPushButton>(janela_, "btnRegistrarOcorrencia"));
}

// A caixa de aviso é modal: o timer a encontra quando ela abre, guarda o texto e a fecha.
void TstAceitacao::fecharProximoAviso(QString* texto) {
    QTimer::singleShot(100, [texto]() {
        if (auto* aviso = qobject_cast<QMessageBox*>(QApplication::activeModalWidget())) {
            if (texto) *texto = aviso->text();
            aviso->done(QMessageBox::Ok);
        }
    });
}

// ------------------------------------------------------------------ registrar ocorrências

void TstAceitacao::cidadaoRegistraOcorrenciaEElaApareceNaTabela() {
    cenario("cidadao registra uma ocorrencia e ela aparece na tabela");
    dado("que o aplicativo abriu com a sessao do cidadao Joao Cidadao");
    QVERIFY(widget<QLabel>(janela_, "labelUsuarioAtual")->text().contains("Cidadao"));
    auto* tabela = widget<QTableWidget>(janela_, "tabelaOcorrencias");
    QCOMPARE(tabela->rowCount(), 0);

    quando("ele informa titulo e endereco e clica em Registrar Ocorrencia");
    registrarOcorrencia("Buraco na Rua Direita", "Rua Direita, 50");

    entao("a tabela mostra a ocorrencia com a situacao Confirmada");
    QCOMPARE(tabela->rowCount(), 1);
    QCOMPARE(tabela->item(0, 1)->text(), QString("Buraco na Rua Direita"));
    QCOMPARE(tabela->item(0, 3)->text(), QString("Rua Direita, 50"));
    QCOMPARE(tabela->item(0, 7)->text(), QString("Confirmada"));
    e("a barra de status informa o protocolo gerado");
    QVERIFY(janela_->statusBar()->currentMessage().contains("Protocolo"));
}

void TstAceitacao::ocorrenciaContinuaNoBancoAoReabrirOAplicativo() {
    cenario("a ocorrencia continua no banco depois de fechar e abrir o aplicativo");
    dado("que o cidadao registrou uma ocorrencia");
    registrarOcorrencia("Lampada queimada", "Praca Tiradentes, 10");
    QCOMPARE(widget<QTableWidget>(janela_, "tabelaOcorrencias")->rowCount(), 1);

    quando("o aplicativo e fechado e aberto de novo sobre o mesmo arquivo SQLite");
    const QString arquivo = pasta_->filePath("aceitacao.db");
    fecharAplicativo();
    abrirAplicativo(arquivo);

    entao("a ocorrencia aparece na tabela, lida do banco");
    auto* tabela = widget<QTableWidget>(janela_, "tabelaOcorrencias");
    QCOMPARE(tabela->rowCount(), 1);
    QCOMPARE(tabela->item(0, 1)->text(), QString("Lampada queimada"));
    e("o status da janela mostra que os dados estao no SQLite");
    QVERIFY(widget<QLabel>(janela_, "labelStatusNucleo")->text().contains("SQLite"));
}

void TstAceitacao::regraDeCapacidadeBloqueiaOcorrenciaExcedente() {
    cenario("a regra de capacidade escolhida pela aplicacao bloqueia o registro excedente");
    dado("que a aplicacao foi montada com no maximo 2 ocorrencias ativas por equipe");
    fecharAplicativo();
    regras_.maxAtivasPorEquipe = 2;
    abrirAplicativo(pasta_->filePath("aceitacao.db"));
    e("o cidadao ja registrou 2 ocorrencias para a equipe 1");
    registrarOcorrencia("Buraco 1", "Rua A, 1");
    registrarOcorrencia("Buraco 2", "Rua B, 2");
    auto* tabela = widget<QTableWidget>(janela_, "tabelaOcorrencias");
    QCOMPARE(tabela->rowCount(), 2);

    quando("ele tenta registrar a terceira");
    QString aviso;
    fecharProximoAviso(&aviso);
    registrarOcorrencia("Buraco 3", "Rua C, 3");

    entao("o aplicativo avisa sobre o limite de capacidade da equipe");
    QVERIFY(aviso.contains("capacidade"));
    QVERIFY(aviso.contains("2 ativas"));
    e("a tabela continua com 2 ocorrencias");
    QCOMPARE(tabela->rowCount(), 2);
}

// ------------------------------------------------------------------ ordens de serviço

void TstAceitacao::equipeExecutaOSEHistoricoMostraConclusao() {
    cenario("a equipe de campo executa a OS e o historico mostra a conclusao no SLA");
    dado("que o cidadao registrou uma ocorrencia em 05/12/2026 as 14:30 para a equipe 1");
    registrarOcorrencia("Buraco na Rua Direita", "Rua Direita, 50");
    auto* spin = widget<QSpinBox>(janela_, "spinOsProtocolo");
    QVERIFY(spin->value() > 0);  // a GUI ja sugere o protocolo recem-criado

    quando("a Equipe de Campo entra e registra a execucao em 06/12/2026 as 10:00 com foto");
    entrarComo("Equipe de Campo");
    digitar(widget<QLineEdit>(janela_, "inputOsData"), "06/12/2026");
    digitar(widget<QLineEdit>(janela_, "inputOsHorario"), "10:00");
    clicar(widget<QPushButton>(janela_, "btnRegistrarExecucaoOS"));

    entao("o historico de OS mostra a execucao como Concluida (dentro de 48 h)");
    auto* historico = widget<QTableWidget>(janela_, "tabelaHistoricoOS");
    QCOMPARE(historico->rowCount(), 1);
    QCOMPARE(historico->item(0, 0)->text(), QString::number(spin->value()));
    QCOMPARE(historico->item(0, 1)->text(), QString("Concluida"));
    e("o percentual de SLA cumprido e 100%");
    QVERIFY(widget<QLabel>(janela_, "labelResumoSLA")->text().contains("100.0%"));
    e("a ocorrencia passa para Realizada");
    QCOMPARE(widget<QTableWidget>(janela_, "tabelaOcorrencias")->item(0, 7)->text(), QString("Realizada"));
}

void TstAceitacao::cidadaoNaoConsegueExecutarOS() {
    cenario("um cidadao nao consegue registrar execucao de OS");
    dado("que existe uma ocorrencia confirmada e a sessao e do cidadao");
    registrarOcorrencia("Buraco", "Rua Direita, 50");

    quando("o cidadao clica em Registrar Execucao");
    QString aviso;
    fecharProximoAviso(&aviso);
    clicar(widget<QPushButton>(janela_, "btnRegistrarExecucaoOS"));

    entao("o aplicativo recusa e explica que a sessao deve ser da Equipe de Campo");
    QVERIFY(aviso.contains("Equipe de Campo"));
    e("o historico de OS continua vazio");
    QCOMPARE(widget<QTableWidget>(janela_, "tabelaHistoricoOS")->rowCount(), 0);
}

// ------------------------------------------------------------------ sistemas (Composite)

void TstAceitacao::arvoreDeSistemasSomaAsOcorrenciasAtivas() {
    cenario("a arvore de sistemas soma as ocorrencias ativas de cada nivel");
    dado("que ha 2 ocorrencias ativas da equipe 1");
    registrarOcorrencia("Buraco 1", "Rua A, 1");
    registrarOcorrencia("Buraco 2", "Rua B, 2");

    quando("o usuario clica em Atualizar Sistemas");
    clicar(widget<QPushButton>(janela_, "btnAtualizarSistemas"));

    entao("a prefeitura, a regional e a equipe 1 mostram 2 ocorrencias ativas");
    auto* arvore = widget<QTreeWidget>(janela_, "arvoreSistemas");
    QCOMPARE(arvore->topLevelItemCount(), 1);
    QTreeWidgetItem* prefeitura = arvore->topLevelItem(0);
    QVERIFY(prefeitura->text(0).contains("Prefeitura"));
    QCOMPARE(prefeitura->text(1), QString("2"));
    QTreeWidgetItem* regional = prefeitura->child(0);
    QCOMPARE(regional->text(1), QString("2"));
    QTreeWidgetItem* equipe = regional->child(0);
    QVERIFY(equipe->text(0).contains("Equipe 1"));
    QCOMPARE(equipe->text(1), QString("2"));
}

// ------------------------------------------------------------------ administração

void TstAceitacao::administradorCadastraUsuario() {
    cenario("o administrador cadastra um usuario pela aba de usuarios");
    dado("que o Administrador entrou no aplicativo");
    entrarComo("Administrador");
    auto* tabela = widget<QTableWidget>(janela_, "tabelaUsuarios");
    auto* combo = widget<QComboBox>(janela_, "comboSessaoUsuario");
    const int linhasAntes = tabela->rowCount();
    const int opcoesAntes = combo->count();

    quando("ele preenche o nome Maria Souza como Cidadao e clica em Cadastrar Usuario");
    digitar(widget<QLineEdit>(janela_, "inputUsrNome"), "Maria Souza");
    widget<QComboBox>(janela_, "comboUsrPapel")->setCurrentText("Cidadao");
    widget<QSpinBox>(janela_, "spinUsrEquipe")->setValue(0);
    clicar(widget<QPushButton>(janela_, "btnCadastrarUsuario"));

    entao("a tabela de usuarios ganha a linha de Maria Souza");
    QCOMPARE(tabela->rowCount(), linhasAntes + 1);
    QCOMPARE(tabela->item(linhasAntes, 1)->text(), QString("Maria Souza"));
    e("ela ja pode ser escolhida para abrir sessao");
    QCOMPARE(combo->count(), opcoesAntes + 1);
}
