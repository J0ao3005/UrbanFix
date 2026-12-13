#include "tst_urbanfix.h"
#include "mainwindow.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QtTest>

void TstUrbanFix::init() {
    INucleoUrbanFix *nucleo = criarNucleoUrbanFix();
    QVERIFY(nucleo != nullptr);
    nucleo->resetarEstado();
    nucleo->inicializarDadosIniciais();
    destruirNucleoUrbanFix(nucleo);
}

void TstUrbanFix::cleanup() {
    INucleoUrbanFix *nucleo = criarNucleoUrbanFix();
    QVERIFY(nucleo != nullptr);
    nucleo->resetarEstado();
    destruirNucleoUrbanFix(nucleo);
}

void TstUrbanFix::dllRegistraOcorrenciaEExecutaOS() {
    INucleoUrbanFix *nucleo = criarNucleoUrbanFix();
    QVERIFY(nucleo != nullptr);

    const auto usuarios = nucleo->listarUsuarios();
    int idCidadao = 0;
    int idEquipe = 0;
    for (const auto &u : usuarios) {
        if (u.papel == "Cidadao" && idCidadao == 0) idCidadao = u.id;
        if (u.papel == "Equipe de Campo" && u.idEquipe == 1 && idEquipe == 0) idEquipe = u.id;
    }
    QVERIFY(idCidadao > 0);
    QVERIFY(idEquipe > 0);

    const int sessaoCidadao = nucleo->abrirSessao(idCidadao);
    QVERIFY(sessaoCidadao > 0);

    DtoDadosOcorrencia dados;
    dados.titulo = "Buraco na Rua Direita";
    dados.data = "05/12/2026";
    dados.horario = "10:00";
    dados.endereco = "Rua Direita, 50";
    dados.foto = "buraco.jpg";
    dados.categoria = "Pavimentacao";
    dados.porte = "Leve";
    dados.idEquipe = 1;

    DtoOcorrencia criada;
    QVERIFY(nucleo->registrarOcorrencia(dados, criada, sessaoCidadao));
    QCOMPARE(criada.situacao, std::string("Confirmada"));
    QCOMPARE(nucleo->totalOcorrencias(), 1);

    const int sessaoEquipe = nucleo->abrirSessao(idEquipe);
    QVERIFY(sessaoEquipe > 0);

    DtoExecucaoOS exec;
    exec.protocoloOcorrencia = criada.protocolo;
    exec.situacao = "Concluida";
    exec.foto = "reparo.jpg";

    QVERIFY(nucleo->registrarExecucaoOS(criada.protocolo, exec, sessaoEquipe));

    const auto historico = nucleo->consultarHistoricoOS("", "", 0, 0, sessaoEquipe);
    QCOMPARE(static_cast<int>(historico.size()), 1);

    destruirNucleoUrbanFix(nucleo);
}

void TstUrbanFix::guiRegistraOcorrenciaAtualizaTabela() {
    MainWindow w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));

    auto *inputTitulo = w.findChild<QLineEdit *>("inputOcTitulo");
    auto *inputEndereco = w.findChild<QLineEdit *>("inputOcEndereco");
    auto *btnRegistrar = w.findChild<QPushButton *>("btnRegistrarOcorrencia");
    auto *tabela = w.findChild<QTableWidget *>("tabelaOcorrencias");

    QVERIFY(inputTitulo != nullptr);
    QVERIFY(inputEndereco != nullptr);
    QVERIFY(btnRegistrar != nullptr);
    QVERIFY(tabela != nullptr);

    QTest::keyClicks(inputTitulo, "Lampada queimada na praca");
    QTest::keyClicks(inputEndereco, "Praca Tiradentes, 10");
    QTest::mouseClick(btnRegistrar, Qt::LeftButton);

    QCOMPARE(tabela->rowCount(), 1);
    QCOMPARE(tabela->item(0, 1)->text(), QString("Lampada queimada na praca"));
}

void TstUrbanFix::guiBloqueiaExecucaoSemEquipeValida() {
    MainWindow w;
    w.show();
    QVERIFY(QTest::qWaitForWindowExposed(&w));

    // Sessao padrao inicia como Cidadao; tentar executar OS sem ser Equipe de Campo deve falhar
    auto *spinProtocolo = w.findChild<QSpinBox *>("spinOsProtocolo");
    auto *btnExecutar = w.findChild<QPushButton *>("btnRegistrarExecucaoOS");
    auto *tabelaHistorico = w.findChild<QTableWidget *>("tabelaHistoricoOS");

    QVERIFY(spinProtocolo != nullptr);
    QVERIFY(btnExecutar != nullptr);
    QVERIFY(tabelaHistorico != nullptr);

    spinProtocolo->setValue(999);
    // Evita bloqueio modal de QMessageBox caso a validacao barrada abra aviso
    QTimer::singleShot(100, []() {
        if (QWidget *modal = QApplication::activeModalWidget()) {
            modal->close();
        }
    });
    QTest::mouseClick(btnExecutar, Qt::LeftButton);

    QCOMPARE(tabelaHistorico->rowCount(), 0);
}

// Handle-Body na fachada da DLL (Sprint 8). O body fica escondido na DLL, então o teste
// observa o efeito: cada handle tem o seu body, e destruir um não afeta o outro.
void TstUrbanFix::handleBodyCicloDeVidaDaFachada() {
    INucleoUrbanFix *a = criarNucleoUrbanFix();
    INucleoUrbanFix *b = criarNucleoUrbanFix();
    QVERIFY(a != nullptr && b != nullptr && a != b);

    // a sessão pertence ao body de "a": o body de "b" não a conhece
    const int sessaoA = a->abrirSessaoSistema();
    QVERIFY(a->gerarAlertasPendencia(sessaoA));
    QVERIFY(!b->gerarAlertasPendencia(sessaoA));

    destruirNucleoUrbanFix(a);                    // libera o handle, o body e as sessões dele

    const int sessaoB = b->abrirSessaoSistema();
    QVERIFY(sessaoB > 0);
    QVERIFY(b->gerarAlertasPendencia(sessaoB));
    destruirNucleoUrbanFix(b);
}

QTEST_MAIN(TstUrbanFix)