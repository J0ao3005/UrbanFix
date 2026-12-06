#undef NDEBUG
#include <cassert>

#include "unit_Repositorio.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/repositorio.h"

namespace {
/** Saída: o Repositorio limpo (ids reiniciados em 100). */
Repositorio& limpo() {
    Repositorio& r = Repositorio::instance();
    r.clear();
    return r;
}

/** Saída: usuário Equipe de Campo da equipe informada. Entradas: id e equipe. */
Usuario equipe(int id, int idEquipe) {
    return Usuario(id, DadosUsuario("Equipe", Data(1990, 1, 1), "Prefeitura", Papel::EQUIPE_CAMPO, idEquipe));
}

/** Saída: ocorrência da equipe 2. Entradas: id, endereço, data, porte e situação. */
Ocorrencia oc(int id, const std::string& local, const Data& data, const std::string& porte,
              const std::string& situacao = SituacaoOcorrencia::CONFIRMADA) {
    return Ocorrencia(id, 7, dadosOcorrencia(local, data, porte, 2), situacao);
}
}  // namespace

void unit_Repositorio_constructor(void) {
    // Construtor privado (singleton): a primeira chamada a instance() cria o objeto vazio.
    Repositorio& r = limpo();
    assert(r.users().empty() && r.occurrences().empty() && r.executions().empty());
    assert(r.pendingSlas().empty() && r.alerts().empty() && r.newId() == 100);
    r.clear();
}

void unit_Repositorio_destructor(void) {
    // Destrutor privado: só a instância estática é destruída, ao fim do programa.
    // O efeito equivalente (exclusão em cascata) é verificado em unit_Repositorio_clear.
}

void unit_Repositorio_instance(void) {
    Repositorio& a = Repositorio::instance();
    Repositorio& b = Repositorio::instance();
    assert(&a == &b);  // sempre o mesmo objeto
    IRepositorio& i = repositorio();
    assert(&i == static_cast<IRepositorio*>(&a));  // a função global devolve o mesmo singleton
}

void unit_Repositorio_clear(void) {
    Repositorio& r = limpo();
    r.newId();
    r.addUser(equipe(r.newId(), 2));
    r.addOccurrence(oc(r.newId(), "Rua", Data(2026, 10, 13), Porte::LEVE));
    r.addExecution(ExecucaoOS(102, SituacaoExecucao::CONCLUIDA, "f.jpg"));
    r.addPendingSla(PendenciaSLA(r.newId(), 102, 2));
    r.addAlert(Alerta(3, 103));
    r.clear();  // exclusão em cascata
    assert(r.users().empty() && r.occurrences().empty() && r.executions().empty());
    assert(r.pendingSlas().empty() && r.alerts().empty());
    assert(r.newId() == 100);  // ids reiniciados
    r.clear();
}

void unit_Repositorio_newId(void) {
    Repositorio& r = limpo();
    assert(r.newId() == 100 && r.newId() == 101 && r.newId() == 102);
    r.clear();
}

void unit_Repositorio_users(void) {
    Repositorio& r = limpo();
    r.addUser(equipe(100, 2));
    r.addUser(equipe(101, 3));
    assert(r.users().size() == 2 && r.users()[1].teamId() == 3);
    r.clear();
}

void unit_Repositorio_occurrences(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(100, "Rua", Data(2026, 10, 13), Porte::LEVE));
    assert(r.occurrences().size() == 1 && r.occurrences()[0].id() == 100);
    r.clear();
}

void unit_Repositorio_executions(void) {
    Repositorio& r = limpo();
    r.addExecution(ExecucaoOS(12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg"));
    assert(r.executions().size() == 1 && r.executions()[0].occurrenceId() == 12);
    r.clear();
}

void unit_Repositorio_pendingSlas(void) {
    Repositorio& r = limpo();
    r.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(r.pendingSlas().size() == 1 && r.pendingSlas()[0].id() == 201);
    r.clear();
}

void unit_Repositorio_alerts(void) {
    Repositorio& r = limpo();
    r.addAlert(Alerta(3, 201));
    assert(r.alerts().size() == 1 && r.alerts()[0].recipientId() == 3);
    r.clear();
}

void unit_Repositorio_addUser(void) {
    Repositorio& r = limpo();
    Usuario u = equipe(100, 2);
    r.addUser(u);
    u = Usuario();
    assert(r.findUser(100) != 0 && r.findUser(100)->teamId() == 2);  // guarda uma cópia
    r.clear();
}

void unit_Repositorio_addOccurrence(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(100, "Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO));
    assert(r.findOccurrence(100) != 0 && r.findOccurrence(100)->weight() == Porte::PESADO);
    r.clear();
}

void unit_Repositorio_updateOccurrenceStatus(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(100, "Rua", Data(2026, 10, 13), Porte::LEVE));
    assert(r.updateOccurrenceStatus(100, SituacaoOcorrencia::REALIZADA));
    const Ocorrencia* o = r.findOccurrence(100);
    assert(o->status() == SituacaoOcorrencia::REALIZADA);
    assert(o->citizenId() == 7 && o->teamId() == 2 && o->details().place() == "Rua");  // resto preservado
    assert(!r.updateOccurrenceStatus(999, SituacaoOcorrencia::REALIZADA));
    r.clear();
}

void unit_Repositorio_addExecution(void) {
    Repositorio& r = limpo();
    ExecucaoOS e(12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg");
    e.attach(2, 1000);
    r.addExecution(e);
    assert(r.findExecution(12) != 0 && r.findExecution(12)->recordedAt() == 1000);
    r.clear();
}

void unit_Repositorio_addPendingSla(void) {
    Repositorio& r = limpo();
    r.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(r.findPendingSla(201) != 0 && r.findPendingSla(201)->occurrenceId() == 12);
    r.clear();
}

void unit_Repositorio_updatePendingSlaStatus(void) {
    Repositorio& r = limpo();
    r.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(r.updatePendingSlaStatus(201, SituacaoPendencia::TRATADA));
    assert(r.findPendingSla(201)->status() == SituacaoPendencia::TRATADA);
    assert(!r.updatePendingSlaStatus(999, SituacaoPendencia::TRATADA));
    r.clear();
}

void unit_Repositorio_addAlert(void) {
    Repositorio& r = limpo();
    assert(r.addAlert(Alerta(3, 201)));
    assert(!r.addAlert(Alerta(3, 201)));  // CT-02: não duplica
    assert(r.addAlert(Alerta(4, 201)) && r.addAlert(Alerta(3, 202)));
    assert(r.alerts().size() == 3);
    r.clear();
}

void unit_Repositorio_countActiveByTeam(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(100, "R1", Data(2026, 10, 13), Porte::LEVE));
    r.addOccurrence(oc(101, "R2", Data(2026, 10, 14), Porte::LEVE));
    r.addOccurrence(oc(102, "R3", Data(2026, 10, 15), Porte::LEVE, SituacaoOcorrencia::REALIZADA));
    assert(r.countActiveByTeam(2) == 2);  // só as Confirmadas
    assert(r.countActiveByTeam(3) == 0);
    r.clear();
}

void unit_Repositorio_countHeavyByTeamAndDate(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(100, "R1", Data(2026, 10, 13), Porte::PESADO));
    r.addOccurrence(oc(101, "R2", Data(2026, 10, 13), Porte::LEVE));
    assert(r.countHeavyByTeamAndDate(2, Data(2026, 10, 13)) == 1);
    assert(r.countHeavyByTeamAndDate(2, Data(2026, 10, 14)) == 0);
    assert(r.countHeavyByTeamAndDate(3, Data(2026, 10, 13)) == 0);
    r.clear();
}

void unit_Repositorio_findUser(void) {
    Repositorio& r = limpo();
    r.addUser(equipe(100, 2));
    assert(r.findUser(100) != 0 && r.findUser(100)->id() == 100);
    assert(r.findUser(101) == 0);
    r.clear();
}

void unit_Repositorio_findOccurrence(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(101, "Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO));
    assert(r.findOccurrence(101) != 0 && r.findOccurrence(101)->details().place() == "Rua Treze, 23");
    assert(r.findOccurrence(102) == 0);
    r.clear();
}

void unit_Repositorio_findPendingSla(void) {
    Repositorio& r = limpo();
    r.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(r.findPendingSla(201) != 0 && r.findPendingSla(202) == 0);
    r.clear();
}

void unit_Repositorio_findExecution(void) {
    Repositorio& r = limpo();
    r.addExecution(ExecucaoOS(12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg"));
    assert(r.findExecution(12) != 0 && r.findExecution(12)->proofPhoto() == "reparo_12.jpg");
    assert(r.findExecution(13) == 0);
    r.clear();
}

void unit_Repositorio_teamExists(void) {
    Repositorio& r = limpo();
    assert(!r.teamExists(2));
    r.addUser(equipe(100, 2));
    r.addUser(Usuario(101, DadosUsuario("Marina", Data(1985, 4, 10), "Prefeitura", Papel::GESTOR, 3)));
    assert(r.teamExists(2));
    assert(!r.teamExists(3));  // só Gestor na equipe 3 não basta
    assert(!r.teamExists(0) && !r.teamExists(-1));
    r.clear();
}

void unit_Repositorio_hasActiveService(void) {
    Repositorio& r = limpo();
    r.addOccurrence(oc(100, "Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO));
    assert(r.hasActiveService("Rua Treze, 23", "Pavimentacao"));
    assert(!r.hasActiveService("Rua Treze, 23", "Limpeza"));
    assert(!r.hasActiveService("Rua Dois", "Pavimentacao"));
    r.updateOccurrenceStatus(100, SituacaoOcorrencia::REALIZADA);
    assert(!r.hasActiveService("Rua Treze, 23", "Pavimentacao"));  // realizada libera o endereço
    r.clear();
}

void unit_Repositorio_hasOpenPending(void) {
    Repositorio& r = limpo();
    r.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(r.hasOpenPending(12) && !r.hasOpenPending(13));
    r.updatePendingSlaStatus(201, SituacaoPendencia::TRATADA);
    assert(!r.hasOpenPending(12));
    r.clear();
}

void run_unit_tests_Repositorio(void) {
    unit_Repositorio_constructor();
    unit_Repositorio_destructor();
    unit_Repositorio_instance();
    unit_Repositorio_clear();
    unit_Repositorio_newId();
    unit_Repositorio_users();
    unit_Repositorio_occurrences();
    unit_Repositorio_executions();
    unit_Repositorio_pendingSlas();
    unit_Repositorio_alerts();
    unit_Repositorio_addUser();
    unit_Repositorio_addOccurrence();
    unit_Repositorio_updateOccurrenceStatus();
    unit_Repositorio_addExecution();
    unit_Repositorio_addPendingSla();
    unit_Repositorio_updatePendingSlaStatus();
    unit_Repositorio_addAlert();
    unit_Repositorio_countActiveByTeam();
    unit_Repositorio_countHeavyByTeamAndDate();
    unit_Repositorio_findUser();
    unit_Repositorio_findOccurrence();
    unit_Repositorio_findPendingSla();
    unit_Repositorio_findExecution();
    unit_Repositorio_teamExists();
    unit_Repositorio_hasActiveService();
    unit_Repositorio_hasOpenPending();
    aprovado("Repositorio", 26);
}
