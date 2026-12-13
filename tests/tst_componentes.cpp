/**
 * \file tst_componentes.cpp
 * \brief Testes das DLLs UrbanFixDados e UrbanFixCore e do FrameworkUrbanFix.
 */

#include "tst_componentes.h"

#include <string>

#include <QTemporaryDir>
#include <QtTest>

#include "fabrica_acesso_dados.h"
#include "framework_urbanfix.h"

namespace {

/** Entradas: pasta e nome. Saída: caminho do arquivo em texto (para a DLL de dados). */
std::string arquivo(const QTemporaryDir& pasta, const char* nome) {
    return pasta.filePath(nome).toLocal8Bit().toStdString();
}

/** Entrada: núcleo. Saída: id do primeiro usuário com o papel (0 se não houver). */
int usuarioCom(INucleoUrbanFix& nucleo, const std::string& papel) {
    for (const auto& u : nucleo.listarUsuarios())
        if (u.papel == papel) return u.id;
    return 0;
}

/** Política de teste: regras diferentes das padrão, para ver que chegam ao núcleo. */
struct PoliticaTeste {
    static const int MAX_ATIVAS_POR_EQUIPE = 3;  ///< ativas por equipe
    static const int MAX_PESADOS_POR_DIA = 2;    ///< pesados por dia
    static const int PRAZO_SLA_HORAS = 24;       ///< prazo do SLA
};

/** Aplicação de teste: registra a ordem em que o framework chama os ganchos. */
class AplicacaoDeTeste : public FrameworkUrbanFix<AplicacaoDeTeste, PoliticaTeste> {
public:
    /** Entrada: arquivo do banco. */
    explicit AplicacaoDeTeste(const std::string& banco) : banco_(banco) {}

    /** Gancho: cria o banco. Saída: acesso a dados. */
    IAcessoDados* criarAcessoDados() {
        ordem += "criar ";
        return criarAcessoDadosSqlite(banco_.c_str());
    }
    /** Gancho: prepara os dados. Entrada: núcleo. */
    void prepararDados(INucleoUrbanFix& nucleo) {
        ordem += "preparar ";
        nucleo.inicializarDadosIniciais();
    }
    /** Gancho obrigatório: "apresenta" (guarda o que o núcleo recebeu). Saída: 42. */
    int apresentar(INucleoUrbanFix& nucleo) {
        ordem += "apresentar ";
        regrasRecebidas = nucleo.regras();
        armazenamento = nucleo.descricaoArmazenamento();
        usuarios = static_cast<int>(nucleo.listarUsuarios().size());
        return 42;
    }
    /** Gancho: libera o banco. Entrada: acesso a dados. */
    void liberarAcessoDados(IAcessoDados* dados) {
        ordem += "liberar";
        destruirAcessoDados(dados);
    }

    std::string ordem;                   ///< ganchos na ordem em que foram chamados
    ConfiguracaoRegras regrasRecebidas;  ///< regras vistas pelo núcleo
    std::string armazenamento;           ///< armazenamento visto pelo núcleo
    int usuarios = 0;                    ///< usuários depois de prepararDados

private:
    std::string banco_;  ///< arquivo SQLite
};

/** Aplicação que só implementa o gancho obrigatório (usa os padrões do framework). */
class AplicacaoMinima : public FrameworkUrbanFix<AplicacaoMinima> {
public:
    /** Gancho obrigatório. Entrada: núcleo. Saída: 0. */
    int apresentar(INucleoUrbanFix&) { return 0; }
};

}  // namespace

void TstComponentes::dadosSqliteGravaELeComDataMappers() {
    QTemporaryDir pasta;
    const std::string banco = arquivo(pasta, "dados.db");

    IAcessoDados* dados = criarAcessoDadosSqlite(banco.c_str());
    QVERIFY(dados->pronto());
    RegistroUsuario u;
    u.id = 100; u.nome = "Ana"; u.nascimento = "1990-01-02"; u.vinculo = "Comunidade"; u.papel = "Cidadao";
    QVERIFY(dados->usuarios().inserir(u));
    QVERIFY(!dados->usuarios().inserir(u));  // chave primária repetida
    u.nome = "Ana Maria";
    QVERIFY(dados->usuarios().atualizar(u));
    RegistroAlerta a;
    a.idDestinatario = 100; a.idPendencia = 7;
    QVERIFY(dados->alertas().inserir(a));
    destruirAcessoDados(dados);

    dados = criarAcessoDadosSqlite(banco.c_str());  // reabre: o que foi gravado continua
    const auto usuarios = dados->usuarios().listar();
    QCOMPARE(static_cast<int>(usuarios.size()), 1);
    QCOMPARE(usuarios[0].nome, std::string("Ana Maria"));
    QCOMPARE(usuarios[0].nascimento, std::string("1990-01-02"));
    QCOMPARE(static_cast<int>(dados->alertas().listar().size()), 1);
    dados->limparTudo();
    QVERIFY(dados->usuarios().listar().empty());
    destruirAcessoDados(dados);
}

void TstComponentes::conexaoUnicaRecusaOutroArquivo() {
    QTemporaryDir pasta;
    const std::string a = arquivo(pasta, "a.db"), b = arquivo(pasta, "b.db");
    IAcessoDados* primeiro = criarAcessoDadosSqlite(a.c_str());
    IAcessoDados* mesmo = criarAcessoDadosSqlite(a.c_str());
    IAcessoDados* outro = criarAcessoDadosSqlite(b.c_str());
    QVERIFY(primeiro->pronto() && mesmo->pronto());  // mesmo arquivo: compartilham a conexão
    QVERIFY(!outro->pronto());                       // singleton: um banco por vez
    destruirAcessoDados(outro);
    destruirAcessoDados(mesmo);
    QVERIFY(primeiro->pronto());  // ainda em uso pelo primeiro
    destruirAcessoDados(primeiro);
}

void TstComponentes::nucleoComBancoInjetadoPersiste() {
    QTemporaryDir pasta;
    const std::string banco = arquivo(pasta, "nucleo.db");
    int protocolo = 0;
    {
        IAcessoDados* dados = criarAcessoDadosSqlite(banco.c_str());
        INucleoUrbanFix* nucleo = criarNucleoUrbanFixCom(dados, nullptr);
        nucleo->inicializarDadosIniciais();
        QVERIFY(QString::fromStdString(nucleo->descricaoArmazenamento()).contains("SQLite"));

        const int cidadao = nucleo->abrirSessao(usuarioCom(*nucleo, "Cidadao"));
        DtoDadosOcorrencia d;
        d.titulo = "Buraco na Rua Direita"; d.data = "05/12/2026"; d.horario = "10:00";
        d.endereco = "Rua Direita, 50"; d.foto = "buraco.jpg"; d.categoria = "Pavimentacao";
        d.porte = "Leve"; d.idEquipe = 1;
        DtoOcorrencia criada;
        QVERIFY(nucleo->registrarOcorrencia(d, criada, cidadao));
        protocolo = criada.protocolo;

        const int equipe = nucleo->abrirSessao(usuarioCom(*nucleo, "Equipe de Campo"));
        DtoExecucaoOS exec;
        exec.situacao = "Concluida"; exec.foto = "reparo.jpg";
        exec.dataReparo = "05/12/2026"; exec.horarioReparo = "16:00";
        QVERIFY(nucleo->registrarExecucaoOS(protocolo, exec, equipe));

        destruirNucleoUrbanFix(nucleo);
        destruirAcessoDados(dados);
    }
    {
        IAcessoDados* dados = criarAcessoDadosSqlite(banco.c_str());
        INucleoUrbanFix* nucleo = criarNucleoUrbanFixCom(dados, nullptr);
        QCOMPARE(nucleo->totalOcorrencias(), 1);
        const int equipe = nucleo->abrirSessao(usuarioCom(*nucleo, "Equipe de Campo"));
        const auto historico = nucleo->consultarHistoricoOS("", "", 0, 0, equipe);
        QCOMPARE(static_cast<int>(historico.size()), 1);
        QCOMPARE(historico[0].protocoloOcorrencia, protocolo);
        int minutos = 0;
        QVERIFY(nucleo->tempoResolucaoMinutos(protocolo, minutos, equipe));
        QCOMPARE(minutos, 6 * 60);
        destruirNucleoUrbanFix(nucleo);
        destruirAcessoDados(dados);
    }
}

void TstComponentes::nucleoSemBancoFuncionaEmMemoria() {
    INucleoUrbanFix* nucleo = criarNucleoUrbanFix();
    nucleo->resetarEstado();
    nucleo->inicializarDadosIniciais();
    QVERIFY(QString::fromStdString(nucleo->descricaoArmazenamento()).contains("Memoria"));
    QCOMPARE(nucleo->regras().maxAtivasPorEquipe, 5);
    QCOMPARE(nucleo->regras().prazoSlaHoras, 48);
    QVERIFY(!nucleo->listarUsuarios().empty());
    nucleo->resetarEstado();
    destruirNucleoUrbanFix(nucleo);
}

// Handle-Body na fachada da DLL (Sprint 8). O body fica escondido na DLL, então o teste
// observa o efeito: cada handle tem o seu body, e destruir um não afeta o outro.
void TstComponentes::handleBodyCicloDeVidaDaFachada() {
    INucleoUrbanFix *a = criarNucleoUrbanFix();
    INucleoUrbanFix *b = criarNucleoUrbanFix();
    QVERIFY(a != nullptr && b != nullptr && a != b);

    const int sessaoA = a->abrirSessaoSistema();
    QVERIFY(a->gerarAlertasPendencia(sessaoA));
    QVERIFY(!b->gerarAlertasPendencia(sessaoA));  // a sessão pertence ao body de "a"

    destruirNucleoUrbanFix(a);

    const int sessaoB = b->abrirSessaoSistema();
    QVERIFY(sessaoB > 0);
    QVERIFY(b->gerarAlertasPendencia(sessaoB));
    b->resetarEstado();
    destruirNucleoUrbanFix(b);
}

void TstComponentes::frameworkControlaOFluxoEInjetaAPolitica() {
    QTemporaryDir pasta;
    AplicacaoDeTeste app(arquivo(pasta, "framework.db"));

    QCOMPARE(app.executar(), 42);  // o código de apresentar() volta por executar()

    QCOMPARE(app.ordem, std::string("criar preparar apresentar liberar"));
    QCOMPARE(app.regrasRecebidas.maxAtivasPorEquipe, 3);
    QCOMPARE(app.regrasRecebidas.maxPesadosPorDia, 2);
    QCOMPARE(app.regrasRecebidas.prazoSlaHoras, 24);
    QVERIFY(QString::fromStdString(app.armazenamento).contains("SQLite"));
    QVERIFY(app.usuarios > 0);

    AplicacaoMinima minima;  // ganchos padrão: sem banco, usuários de demonstração
    QCOMPARE(minima.executar(), 0);
}

void TstComponentes::politicaPadraoTemOsValoresDoDER() {
    const ConfiguracaoRegras r = FrameworkUrbanFix<AplicacaoMinima>::regrasDaPolitica();
    QCOMPARE(r.maxAtivasPorEquipe, 5);
    QCOMPARE(r.maxPesadosPorDia, 1);
    QCOMPARE(r.prazoSlaHoras, 48);
}
