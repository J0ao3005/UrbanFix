#undef NDEBUG
#include "funcional_tests.h"

#include <cassert>
#include <cmath>
#include <ctime>
#include <iostream>

#include "../../src/constantes.h"
#include "../../src/fabrica.h"
#include "../../src/i_repositorio.h"
#include "../../src/i_servico_ocorrencias.h"
#include "../../src/i_servico_ordens_servico.h"
#include "../../src/i_servico_usuarios.h"

// Os testes funcionais usam SOMENTE a API pública: interfaces (i_*.h, regra.h,
// consulta.h) e a fábrica. Nenhuma classe concreta é incluída aqui.

namespace {

/**
 * Dono de um objeto criado pela fábrica: libera com delete ao sair do escopo.
 * Entrada (construtor): ponteiro devolvido por criar...(). Saída (operator*): o objeto pela interface.
 */
template <class T>
class Dono {
public:
    explicit Dono(T* p) : p_(p) {}
    ~Dono() { delete p_; }
    T& operator*() const { return *p_; }

private:
    Dono(const Dono&);
    Dono& operator=(const Dono&);
    T* p_;
};

/** Imprime a verificação aprovada. Entrada: descrição do passo. Saída: nenhuma. */
void ok(const char* passo) { std::cout << "    [ok] " << passo << std::endl; }

/** Compara números reais. Entradas: a e b. Saída: true se a diferença for menor que 1e-6. */
bool igual(double a, double b) { return std::fabs(a - b) < 1e-6; }

/**
 * Monta os dados de uma ocorrência no formato do CT-01 do Projeto da API.
 * Entradas: endereço, data, porte, equipe e, opcionalmente, categoria, foto e horário.
 * Saída: DadosOcorrencia pronto para registrar.
 */
DadosOcorrencia ocorrencia(const std::string& local, const Data& data, const std::string& porte,
                           int equipe, const std::string& categoria = "Pavimentacao",
                           const std::string& foto = "buraco.jpg",
                           const std::string& horario = "10:15") {
    return DadosOcorrencia("Buraco na via", data, horario, local, foto, categoria, porte, equipe);
}

/** Entrada: protocolo. Saída: situação atual da ocorrência no Repositorio. */
std::string situacao(int idOc) { return repositorio().findOccurrence(idOc)->status(); }

/** Regra de exemplo de outra prefeitura: só aceita três categorias. */
class RegraCategoriasPermitidas : public Regra<DadosOcorrencia> {
public:
    /** Entrada: dados da ocorrência. Saída: true se a categoria for atendida pela prefeitura. */
    bool allows(const DadosOcorrencia& d) const {
        return d.category() == "Pavimentacao" || d.category() == "Iluminacao" ||
               d.category() == "Limpeza";
    }
};

}  // namespace

// =====================================================================
// 1) Cadastro: Administrador e Cidadão
// =====================================================================
void cadastroFuncionalTest() {
    std::cout << "cadastroFuncionalTest" << std::endl;
    repositorio().clear();

    // carga inicial
    Usuario admin(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR));
    Sessao sessaoAdmin(admin);
    Dono<IServicoUsuarios> donoUsuarios(criarServicoUsuarios());
    IServicoUsuarios& usuarios = *donoUsuarios;
    int idAdmin = usuarios.add(sessaoAdmin);
    assert(idAdmin > 0);

    // --- Cadastrar usuário ---
    DadosUsuario dadosCarlos("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2);
    Usuario carlos;
    assert(usuarios.registrar(dadosCarlos, carlos, idAdmin));
    assert(carlos.id() >= 100 && carlos.role() == Papel::EQUIPE_CAMPO && carlos.teamId() == 2);
    ok("CT-01 Administrador cadastra Carlos (Equipe de Campo, equipe 2)");

    Usuario repetido;
    assert(!usuarios.registrar(dadosCarlos, repetido, idAdmin));
    assert(repetido.id() == 0);
    ok("CT-02 cadastro duplicado (nome + nascimento) recusado; saida nao muda");

    Usuario invalido;
    assert(!usuarios.registrar(DadosUsuario("Ana Lima", Data(1990, 3, 2), "Prefeitura", Papel::EQUIPE_CAMPO), invalido, idAdmin));
    assert(!usuarios.registrar(DadosUsuario("Bia", Data(1990, 3, 2), "Prefeitura", Papel::ADMINISTRADOR), invalido, idAdmin));
    assert(!usuarios.registrar(DadosUsuario("", Data(1990, 3, 2), "Prefeitura", Papel::CIDADAO), invalido, idAdmin));
    assert(!usuarios.registrar(DadosUsuario("Caio", Data(1990, 2, 30), "Comunidade", Papel::CIDADAO), invalido, idAdmin));
    assert(!usuarios.registrar(DadosUsuario("Davi", Data(1990, 2, 1), "Comunidade", Papel::CIDADAO, 3), invalido, idAdmin));
    ok("Recusa equipe ausente, papel proibido, nome vazio, data invalida e cidadao com equipe");

    Usuario joao, marina;
    assert(usuarios.registrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO), joao, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Marina Costa", Data(1985, 4, 10), "Prefeitura", Papel::GESTOR, 2), marina, idAdmin));
    Sessao sessaoJoao(joao);
    int idJoaoUsuarios = usuarios.add(sessaoJoao);
    assert(!usuarios.registrar(DadosUsuario("Eva", Data(2000, 1, 1), "Comunidade", Papel::CIDADAO), invalido, idJoaoUsuarios));
    ok("Somente o Administrador cadastra usuarios");

    // --- Cadastrar ocorrência urbana (com a regra de capacidade da prefeitura) ---
    Dono<IServicoOcorrencias> donoOcorrencias(criarServicoOcorrencias());
    IServicoOcorrencias& ocorrencias = *donoOcorrencias;
    Dono<Regra<DadosOcorrencia> > donoCapacidade(criarRegraCapacidadeEquipe());  // 5 ativas e 1 Pesado por dia
    Regra<DadosOcorrencia>& capacidade = *donoCapacidade;
    ocorrencias.add(capacidade);
    int idJoao = ocorrencias.add(sessaoJoao);

    Ocorrencia nova;
    assert(ocorrencias.registrar(ocorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), nova, idJoao));
    assert(nova.id() >= 100 && nova.status() == SituacaoOcorrencia::CONFIRMADA);
    assert(nova.teamId() == 2 && nova.citizenId() == joao.id() && nova.weight() == Porte::PESADO);
    std::time_t abertura = 0, prazo = 0;
    assert(nova.details().limitTime(0, abertura) && nova.details().limitTime(Sla::HORAS, prazo));
    assert(prazo - abertura == 48 * 3600);
    ok("CT-01 Cidadao registra ocorrencia Pesada: Confirmada, exclusiva da equipe 2, prazo de 48 h");

    Ocorrencia outra;
    assert(!ocorrencias.registrar(ocorrencia("Rua Dois, 10", Data(2026, 10, 13), Porte::PESADO, 2), outra, idJoao));
    assert(outra.id() == 0);
    ok("CT-02 segundo servico Pesado da equipe 2 no mesmo dia recusado (RegraCapacidadeEquipe)");

    assert(!ocorrencias.registrar(ocorrencia("Rua Dois, 10", Data(2026, 10, 14), Porte::LEVE, 2, "Pavimentacao", ""), outra, idJoao));
    assert(!ocorrencias.registrar(ocorrencia("Rua Dois, 10", Data(2026, 10, 14), Porte::LEVE, 2, "Pavimentacao", "f.jpg", "25:00"), outra, idJoao));
    assert(!ocorrencias.registrar(ocorrencia("Rua Dois, 10", Data(2026, 10, 14), "Medio", 2), outra, idJoao));
    assert(!ocorrencias.registrar(ocorrencia("Rua Dois, 10", Data(2026, 10, 14), Porte::LEVE, 9), outra, idJoao));
    ok("CT-02 recusa sem foto, horario invalido, porte invalido e equipe inexistente");

    assert(!ocorrencias.registrar(ocorrencia("Rua Treze, 23", Data(2026, 10, 15), Porte::LEVE, 2), outra, idJoao));
    ok("Exclusividade: mesmo endereco e categoria ja ativos nao entram em outra fila");

    assert(ocorrencias.registrar(ocorrencia("Rua Dois, 10", Data(2026, 10, 14), Porte::PESADO, 2), outra, idJoao));
    assert(ocorrencias.registrar(ocorrencia("Rua Tres, 1", Data(2026, 10, 15), Porte::LEVE, 2), outra, idJoao));
    assert(ocorrencias.registrar(ocorrencia("Rua Quatro, 2", Data(2026, 10, 16), Porte::LEVE, 2), outra, idJoao));
    assert(ocorrencias.registrar(ocorrencia("Rua Cinco, 3", Data(2026, 10, 17), Porte::LEVE, 2), outra, idJoao));
    assert(repositorio().countActiveByTeam(2) == 5);
    assert(!ocorrencias.registrar(ocorrencia("Rua Seis, 4", Data(2026, 10, 18), Porte::LEVE, 2), outra, idJoao));
    ok("CT-02 capacidade: a 6a ocorrencia ativa da equipe 2 e recusada");

    Sessao sessaoCarlos(carlos);
    int idCarlos = ocorrencias.add(sessaoCarlos);
    assert(!ocorrencias.registrar(ocorrencia("Rua Sete, 5", Data(2026, 10, 18), Porte::LEVE, 2), outra, idCarlos));
    ok("Somente o Cidadao registra ocorrencias");

    // --- Consultar ocorrência urbana ---
    assert(ocorrencias.query(FiltroOcorrencia(Data(2026, 10, 1), Data(2026, 10, 31)), idJoao).size() == 5);
    Colecao<Ocorrencia> fila = ocorrencias.query(
        FiltroOcorrencia(Data(2026, 10, 13), Data(2026, 10, 13), SituacaoOcorrencia::CONFIRMADA), idCarlos);
    assert(fila.size() == 1);
    Iterador<Ocorrencia> it = fila.iterator();
    assert(it.hasNext() && it.next().id() == nova.id() && !it.hasNext());
    ok("CT-01 Equipe 2 filtra por periodo e situacao e percorre com o iterador");

    assert(ocorrencias.query(FiltroOcorrencia(Data(2026, 11, 1), Data(2026, 11, 30)), idCarlos).empty());
    assert(ocorrencias.query(FiltroOcorrencia(Data(), Data(), "", 3), idCarlos).empty());
    ok("CT-02 periodo sem ocorrencias ou outra equipe: colecao vazia");

    Sessao sessaoMarina(marina);
    int idMarina = ocorrencias.add(sessaoMarina);
    assert(ocorrencias.query(FiltroOcorrencia(), idMarina).size() == 5);
    assert(ocorrencias.query(FiltroOcorrencia(), 999999).empty());
    ok("Gestor ve todas; sessao inexistente nao ve nada");
}

// =====================================================================
// 2) Atendimento: Equipe de Campo
// =====================================================================
void atendimentoFuncionalTest() {
    std::cout << "atendimentoFuncionalTest" << std::endl;
    repositorio().clear();

    Usuario admin(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR));
    Sessao sessaoAdmin(admin);
    Dono<IServicoUsuarios> donoUsuarios(criarServicoUsuarios());
    IServicoUsuarios& usuarios = *donoUsuarios;
    int idAdmin = usuarios.add(sessaoAdmin);

    Usuario carlos, pedro, joao, maria, marina;
    usuarios.registrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), carlos, idAdmin);
    usuarios.registrar(DadosUsuario("Pedro Alves", Data(1990, 1, 9), "Prefeitura", Papel::EQUIPE_CAMPO, 3), pedro, idAdmin);
    usuarios.registrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO), joao, idAdmin);
    usuarios.registrar(DadosUsuario("Maria Souza", Data(2001, 8, 3), "Comunidade", Papel::CIDADAO), maria, idAdmin);
    usuarios.registrar(DadosUsuario("Marina Costa", Data(1985, 4, 10), "Prefeitura", Papel::GESTOR, 2), marina, idAdmin);
    Sessao sessaoCarlos(carlos), sessaoPedro(pedro), sessaoJoao(joao), sessaoMaria(maria), sessaoMarina(marina);

    // João abre 4 ocorrências da equipe 2 e Maria abre 1
    Dono<IServicoOcorrencias> donoOcorrencias(criarServicoOcorrencias());
    IServicoOcorrencias& ocorrencias = *donoOcorrencias;
    Dono<Regra<DadosOcorrencia> > donoCapacidade(criarRegraCapacidadeEquipe());  // 5 ativas e 1 Pesado por dia
    Regra<DadosOcorrencia>& capacidade = *donoCapacidade;
    ocorrencias.add(capacidade);
    int idJoaoOc = ocorrencias.add(sessaoJoao);
    int idMariaOc = ocorrencias.add(sessaoMaria);
    Ocorrencia o1, o2, o3, o4, o5;
    assert(ocorrencias.registrar(ocorrencia("Rua A, 1", Data(2026, 10, 5), Porte::LEVE, 2), o1, idJoaoOc));
    assert(ocorrencias.registrar(ocorrencia("Rua B, 2", Data(2026, 10, 6), Porte::LEVE, 2), o2, idJoaoOc));
    assert(ocorrencias.registrar(ocorrencia("Rua C, 3", Data(2026, 10, 7), Porte::LEVE, 2), o3, idJoaoOc));
    assert(ocorrencias.registrar(ocorrencia("Rua D, 4", Data(2026, 10, 8), Porte::PESADO, 2), o4, idJoaoOc));
    assert(ocorrencias.registrar(ocorrencia("Rua E, 5", Data(2026, 10, 9), Porte::LEVE, 2, "Iluminacao"), o5, idMariaOc));

    // --- fila da equipe ---
    Dono<IServicoOrdensServico> donoOrdens(criarServicoOrdensServico());
    IServicoOrdensServico& ordens = *donoOrdens;
    int idCarlos = ordens.add(sessaoCarlos);
    int idPedro = ordens.add(sessaoPedro);
    assert(ordens.listPending(2, idCarlos).size() == 5);
    assert(ordens.listPending(3, idCarlos).empty());
    ok("listPending: Carlos ve as 5 pendentes da equipe 2 e nada da equipe 3");

    // --- Registrar execução de OS ---
    assert(!ordens.record(o1.id(), ExecucaoOS(o1.id(), SituacaoExecucao::CONCLUIDA, "reparo.jpg", Data(2026, 10, 5), "12:15"), idPedro));
    ok("Exclusividade: equipe 3 nao registra execucao em ocorrencia da equipe 2");

    assert(ordens.record(o1.id(), ExecucaoOS(o1.id(), SituacaoExecucao::CONCLUIDA, "reparo_1.jpg", Data(2026, 10, 5), "12:15"), idCarlos));
    int minutos = 0;
    assert(ordens.resolutionTime(o1.id(), minutos, idCarlos) && minutos == 120);
    assert(situacao(o1.id()) == SituacaoOcorrencia::REALIZADA);
    ok("CT-01 Concluida com foto: OS no historico e resolutionTime = 120 min");

    assert(!ordens.record(o1.id(), ExecucaoOS(o1.id(), SituacaoExecucao::IMPEDIDA, "foto.jpg", Data(2026, 10, 6), "08:00"), idCarlos));
    assert(situacao(o1.id()) == SituacaoOcorrencia::REALIZADA);
    ok("CT-02 segunda execucao da mesma ocorrencia recusada; situacao anterior permanece");

    assert(!ordens.record(o2.id(), ExecucaoOS(o2.id(), SituacaoExecucao::CONCLUIDA, ""), idCarlos));
    assert(!ordens.record(o2.id(), ExecucaoOS(o2.id(), "Feita", "f.jpg"), idCarlos));
    assert(!ordens.record(o2.id(), ExecucaoOS(o2.id(), SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 6), "09:00"), idCarlos));
    assert(!ordens.record(o2.id(), ExecucaoOS(o3.id(), SituacaoExecucao::CONCLUIDA, "f.jpg"), idCarlos));
    ok("CT-02 recusa foto vazia, situacao invalida, reparo antes da abertura e ids divergentes");

    assert(ordens.record(o2.id(), ExecucaoOS(o2.id(), SituacaoExecucao::CONCLUIDA, "r2.jpg", Data(2026, 10, 6), "20:15"), idCarlos));   // 10 h
    assert(ordens.record(o3.id(), ExecucaoOS(o3.id(), SituacaoExecucao::CONCLUIDA, "r3.jpg", Data(2026, 10, 8), "16:15"), idCarlos));   // 30 h
    assert(ordens.record(o4.id(), ExecucaoOS(o4.id(), SituacaoExecucao::CONCLUIDA, "r4.jpg", Data(2026, 10, 10), "22:15"), idCarlos));  // 60 h
    assert(repositorio().findExecution(o4.id())->status() == SituacaoExecucao::CONCLUIDA_ATRASO);
    ok("Reparo apos 60 h vira 'Concluida com Atraso' (decidido pelo servico)");

    // --- Consultar histórico de OS e SLA ---
    int idJoao = ordens.add(sessaoJoao);
    FiltroHistorico outubro(Data(2026, 10, 1), Data(2026, 10, 31));
    Colecao<ExecucaoOS> meu = ordens.query(outubro, idJoao);
    assert(meu.size() == 4);
    for (Iterador<ExecucaoOS> it = meu.iterator(); it.hasNext();)
        assert(repositorio().findOccurrence(it.next().occurrenceId())->citizenId() == joao.id());
    double perc = -1;
    assert(ordens.slaPercentage(outubro, perc, idJoao) && igual(perc, 75.0));
    ok("CT-01 Joao ve so os seus 4 registros; slaPercentage = 75,0");

    double antes = perc;
    FiltroHistorico outroCidadao(Data(2026, 10, 1), Data(2026, 10, 31), maria.id());
    assert(ordens.query(outroCidadao, idJoao).empty());
    assert(!ordens.slaPercentage(outroCidadao, perc, idJoao) && igual(perc, antes));
    ok("CT-02 Joao consultando outro cidadao: vazio e false, sem revelar dados");

    // --- registro em lote: tudo ou nada ---
    Colecao<ExecucaoOS> lote;
    lote.add(ExecucaoOS(o5.id(), SituacaoExecucao::IMPEDIDA, "poste.jpg", Data(2026, 10, 9), "11:00"));
    lote.add(ExecucaoOS(o1.id(), SituacaoExecucao::CONCLUIDA, "x.jpg"));  // já executada
    assert(!ordens.record(2, lote, idCarlos));
    assert(repositorio().findExecution(o5.id()) == 0);
    Colecao<ExecucaoOS> loteValido;
    loteValido.add(ExecucaoOS(o5.id(), SituacaoExecucao::IMPEDIDA, "poste.jpg", Data(2026, 10, 9), "11:00"));
    assert(!ordens.record(3, loteValido, idCarlos));  // equipe diferente da sessão
    assert(ordens.record(2, loteValido, idCarlos));
    assert(situacao(o5.id()) == SituacaoOcorrencia::IMPEDIDA);
    assert(!ordens.resolutionTime(o5.id(), minutos, idCarlos));
    ok("Lote com item invalido nao grava nada; lote valido grava (Impedida, sem tempo de resolucao)");

    // --- visão da equipe e do gestor ---
    double percEquipe = 0;
    assert(ordens.query(FiltroHistorico(), idCarlos).size() == 5);
    assert(ordens.slaPercentage(FiltroHistorico(), percEquipe, idCarlos) && igual(percEquipe, 60.0));
    assert(ordens.query(FiltroHistorico(Data(), Data(), 0, 3), idCarlos).empty());
    int idMarina = ordens.add(sessaoMarina);
    assert(ordens.query(FiltroHistorico(Data(), Data(), maria.id()), idMarina).size() == 1);
    assert(ordens.resolutionTime(o3.id(), minutos, idMarina) && minutos == 30 * 60);
    assert(!ordens.resolutionTime(o3.id(), minutos, idJoao));
    ok("Equipe 2: 5 execucoes e SLA 60%; Gestor ve qualquer cidadao e o tempo de resolucao");

    assert(repositorio().countActiveByTeam(2) == 0);
    assert(ordens.listPending(2, idCarlos).empty());
    ok("Execucoes liberaram toda a capacidade ativa da equipe 2");
}

// =====================================================================
// 3) Fluxo complexo: todos os atores, regras do cliente e alertas
// =====================================================================
void complexFuncionalTest() {
    std::cout << "complexFuncionalTest" << std::endl;
    IRepositorio& repo = repositorio();
    repo.clear();

    Usuario admin(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR));
    Usuario sistema(2, DadosUsuario("Sistema", Data(1980, 1, 1), "Prefeitura", Papel::SISTEMA));
    Sessao sessaoAdmin(admin), sessaoSistema(sistema);

    Dono<IServicoUsuarios> donoUsuarios(criarServicoUsuarios());
    IServicoUsuarios& usuarios = *donoUsuarios;
    Dono<IServicoOcorrencias> donoOcorrencias(criarServicoOcorrencias());
    IServicoOcorrencias& ocorrencias = *donoOcorrencias;
    Dono<IServicoOrdensServico> donoOrdens(criarServicoOrdensServico());
    IServicoOrdensServico& ordens = *donoOrdens;
    int idAdmin = usuarios.add(sessaoAdmin);

    Usuario carlos, pedro, marina, rafael, joao, maria;
    assert(usuarios.registrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), carlos, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Pedro Alves", Data(1990, 1, 9), "Prefeitura", Papel::EQUIPE_CAMPO, 3), pedro, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Marina Costa", Data(1985, 4, 10), "Prefeitura", Papel::GESTOR, 2), marina, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Rafael Lima", Data(1983, 2, 22), "Prefeitura", Papel::GESTOR, 3), rafael, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO), joao, idAdmin));
    assert(usuarios.registrar(DadosUsuario("Maria Souza", Data(2001, 8, 3), "Comunidade", Papel::CIDADAO), maria, idAdmin));
    Sessao sessaoCarlos(carlos), sessaoPedro(pedro), sessaoMarina(marina), sessaoRafael(rafael),
        sessaoJoao(joao), sessaoMaria(maria);
    ok("Administrador cadastra 2 equipes, 2 gestores e 2 cidadaos");

    // duas regras plugadas pela prefeitura cliente
    Dono<Regra<DadosOcorrencia> > donoCapacidade(criarRegraCapacidadeEquipe());  // 5 ativas e 1 Pesado por dia
    Regra<DadosOcorrencia>& capacidade = *donoCapacidade;
    RegraCategoriasPermitidas categorias;
    ocorrencias.add(capacidade);
    ocorrencias.add(categorias);
    int idJoaoOc = ocorrencias.add(sessaoJoao);
    int idMariaOc = ocorrencias.add(sessaoMaria);
    Ocorrencia a, b, c, recusada;
    assert(!ocorrencias.registrar(ocorrencia("Praca Tiradentes", Data(2026, 10, 20), Porte::LEVE, 2, "Jardinagem"), recusada, idJoaoOc));
    ok("Regra<DadosOcorrencia> da prefeitura recusa categoria nao atendida");

    assert(ocorrencias.registrar(ocorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), a, idJoaoOc));
    assert(ocorrencias.registrar(ocorrencia("Rua Direita, 99", Data(2026, 10, 14), Porte::LEVE, 3, "Iluminacao"), b, idMariaOc));
    assert(ocorrencias.registrar(ocorrencia("Rua Nova, 7", Data(2099, 1, 10), Porte::LEVE, 2, "Limpeza"), c, idJoaoOc));
    ok("Ocorrencias A (equipe 2, vencida), B (equipe 3, vencida) e C (equipe 2, no prazo)");

    // --- Alertar sobre pendência de SLA ---
    int idSistema = ordens.add(sessaoSistema);
    int idMarina = ordens.add(sessaoMarina);
    int idRafael = ordens.add(sessaoRafael);
    int idJoao = ordens.add(sessaoJoao);
    assert(!ordens.generatePendingAlerts(idMarina));
    ok("Somente a sessao do Sistema executa a rotina de alertas");

    assert(ordens.generatePendingAlerts(idSistema));
    Colecao<Alerta> alertasMarina = ordens.query(FiltroAlerta(), idMarina);
    assert(alertasMarina.size() == 1);
    int idPendenciaA = alertasMarina.at(0).pendingSlaId();  // guarda o id: os vetores podem realocar
    assert(repo.findPendingSla(idPendenciaA)->occurrenceId() == a.id());
    assert(ordens.query(FiltroAlerta(), idRafael).size() == 1);
    assert(ordens.query(FiltroAlerta(), idJoao).empty());
    ok("CT-01 Marina recebe 1 alerta (A), Rafael 1 (B), Cidadao nenhum");

    assert(ordens.generatePendingAlerts(idSistema));
    assert(ordens.query(FiltroAlerta(), idMarina).size() == 1);
    assert(repo.pendingSlas().size() == 2);
    ok("CT-02 rodar a rotina de novo nao duplica pendencias nem alertas");

    // pendência registrada por um sistema externo (fora desta API)
    repo.addPendingSla(PendenciaSLA(repo.newId(), c.id(), c.teamId()));
    assert(ordens.generatePendingAlerts(idSistema));
    assert(ordens.query(FiltroAlerta(), idMarina).size() == 2);
    ok("Pendencia externa da ocorrencia C gera o 2o alerta da Marina");

    // equipe 2 atende A dentro do prazo; equipe 3 registra B como impedida
    int idCarlos = ordens.add(sessaoCarlos);
    int idPedro = ordens.add(sessaoPedro);
    assert(ordens.record(a.id(), ExecucaoOS(a.id(), SituacaoExecucao::CONCLUIDA, "reparo_a.jpg", Data(2026, 10, 14), "09:15"), idCarlos));
    assert(ordens.record(b.id(), ExecucaoOS(b.id(), SituacaoExecucao::IMPEDIDA, "poste.jpg", Data(2026, 10, 14), "15:00"), idPedro));
    assert(ordens.generatePendingAlerts(idSistema));
    assert(repo.findPendingSla(idPendenciaA)->status() == SituacaoPendencia::TRATADA);
    assert(ordens.query(FiltroAlerta(), idMarina).size() == 1);
    assert(ordens.query(FiltroAlerta(), idRafael).empty());
    ok("CT-02 pendencias tratadas deixam de aparecer: Marina 1 (C), Rafael 0");

    Ocorrencia d;
    assert(ocorrencias.registrar(ocorrencia("Rua Treze, 23", Data(2026, 10, 21), Porte::PESADO, 2), d, idJoaoOc));
    ok("Mesmo endereco volta a ser aceito depois que o servico anterior foi realizado");

    // histórico e SLA na visão do Gestor e do Administrador
    double perc = 0;
    assert(ordens.slaPercentage(FiltroHistorico(), perc, idMarina) && igual(perc, 50.0));
    assert(ordens.slaPercentage(FiltroHistorico(Data(), Data(), 0, 2), perc, idMarina) && igual(perc, 100.0));
    int idAdminOS = ordens.add(sessaoAdmin);
    assert(ordens.query(FiltroHistorico(Data(), Data(), 0, 3), idAdminOS).size() == 1);
    int idAdminOc = ocorrencias.add(sessaoAdmin);
    assert(ocorrencias.query(FiltroOcorrencia(Data(), Data(), SituacaoOcorrencia::CONFIRMADA), idAdminOc).size() == 2);
    ok("Gestor: SLA geral 50% e equipe 2 100%; Administrador consulta tudo");

    // sessões
    assert(ordens.remove(idCarlos));
    assert(!ordens.remove(idCarlos));
    assert(!ordens.record(c.id(), ExecucaoOS(c.id(), SituacaoExecucao::CONCLUIDA, "r.jpg", Data(2099, 1, 10), "11:00"), idCarlos));
    assert(ordens.listPending(2, idJoaoOc).empty());  // id de sessão de outro serviço não vale aqui
    int idCarlosNovo = ordens.add(sessaoCarlos);
    assert(ordens.record(c.id(), ExecucaoOS(c.id(), SituacaoExecucao::CONCLUIDA, "r.jpg", Data(2099, 1, 10), "11:00"), idCarlosNovo));
    assert(ordens.generatePendingAlerts(idSistema));
    Colecao<Alerta> finais = ordens.query(FiltroAlerta(), idMarina);
    assert(finais.size() == 1);
    assert(repo.findPendingSla(finais.at(0).pendingSlaId())->occurrenceId() == d.id());
    ok("Sessao encerrada perde acesso; nova sessao conclui C; Marina fica so com o alerta de D (vencida)");
}
