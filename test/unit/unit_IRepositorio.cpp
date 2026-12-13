#undef NDEBUG
#include <cassert>
#if __cplusplus >= 201103L
#include <type_traits>
#endif

#include "unit_IRepositorio.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "i_repositorio.h"
#include "repositorio.h"
#include "acesso_dados_memoria.h"

// Testes da INTERFACE IRepositorio: cada operação é chamada SOMENTE pela interface
// (IRepositorio&, obtida pela função global repositorio()), verificando o contrato
// documentado em i_repositorio.h e o despacho para a classe concreta.

namespace {
/** Saída: a interface do Repositorio, limpa. */
IRepositorio& r() {
    IRepositorio& i = repositorio();
    i.clear();
    return i;
}
}  // namespace

void unit_IRepositorio_constructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::is_abstract<IRepositorio>::value, "IRepositorio deve ser abstrata");
    static_assert(std::is_base_of<IRepositorio, Repositorio>::value, "Repositorio implementa IRepositorio");
#endif
    IRepositorio& i = repositorio();  // a única forma de obter a interface
    assert(dynamic_cast<Repositorio*>(&i) == &Repositorio::instance());
}

void unit_IRepositorio_destructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::has_virtual_destructor<IRepositorio>::value, "destrutor virtual");
#endif
    // O destrutor do singleton é privado: nada a destruir pela interface.
}

void unit_IRepositorio_clear(void) {
    IRepositorio& i = r();
    i.addUser(Usuario(i.newId(), DadosUsuario("A", Data(1990, 1, 1), "X", Papel::CIDADAO)));
    i.clear();
    assert(i.users().empty() && i.newId() == 100);
    i.clear();
}

void unit_IRepositorio_newId(void) {
    IRepositorio& i = r();
    int a = i.newId();
    assert(i.newId() == a + 1);
    i.clear();
}

void unit_IRepositorio_users(void) {
    IRepositorio& i = r();
    assert(i.users().empty());
    i.addUser(Usuario(100, DadosUsuario("A", Data(1990, 1, 1), "X", Papel::CIDADAO)));
    assert(i.users().size() == 1);
    i.clear();
}

void unit_IRepositorio_occurrences(void) {
    IRepositorio& i = r();
    i.addOccurrence(Ocorrencia(100, 7, dadosOcorrencia("Rua", Data(2026, 10, 13), Porte::LEVE, 2), SituacaoOcorrencia::CONFIRMADA));
    assert(i.occurrences().size() == 1);
    i.clear();
}

void unit_IRepositorio_executions(void) {
    IRepositorio& i = r();
    i.addExecution(ExecucaoOS(12, SituacaoExecucao::CONCLUIDA, "f.jpg"));
    assert(i.executions().size() == 1);
    i.clear();
}

void unit_IRepositorio_pendingSlas(void) {
    IRepositorio& i = r();
    i.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(i.pendingSlas().size() == 1);
    i.clear();
}

void unit_IRepositorio_alerts(void) {
    IRepositorio& i = r();
    i.addAlert(Alerta(3, 201));
    assert(i.alerts().size() == 1);
    i.clear();
}

void unit_IRepositorio_addUser(void) {
    IRepositorio& i = r();
    i.addUser(Usuario(100, DadosUsuario("A", Data(1990, 1, 1), "X", Papel::CIDADAO)));
    assert(i.findUser(100) != 0);
    i.clear();
}

void unit_IRepositorio_addOccurrence(void) {
    IRepositorio& i = r();
    i.addOccurrence(Ocorrencia(100, 7, dadosOcorrencia("Rua", Data(2026, 10, 13), Porte::LEVE, 2), SituacaoOcorrencia::CONFIRMADA));
    assert(i.findOccurrence(100) != 0);
    i.clear();
}

void unit_IRepositorio_updateOccurrenceStatus(void) {
    IRepositorio& i = r();
    assert(!i.updateOccurrenceStatus(100, SituacaoOcorrencia::REALIZADA));  // inexistente
    i.addOccurrence(Ocorrencia(100, 7, dadosOcorrencia("Rua", Data(2026, 10, 13), Porte::LEVE, 2), SituacaoOcorrencia::CONFIRMADA));
    assert(i.updateOccurrenceStatus(100, SituacaoOcorrencia::IMPEDIDA));
    assert(i.findOccurrence(100)->status() == SituacaoOcorrencia::IMPEDIDA);
    i.clear();
}

void unit_IRepositorio_addExecution(void) {
    IRepositorio& i = r();
    i.addExecution(ExecucaoOS(12, SituacaoExecucao::CONCLUIDA, "f.jpg"));
    assert(i.findExecution(12) != 0);
    i.clear();
}

void unit_IRepositorio_addPendingSla(void) {
    IRepositorio& i = r();
    i.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(i.findPendingSla(201) != 0 && i.hasOpenPending(12));
    i.clear();
}

void unit_IRepositorio_updatePendingSlaStatus(void) {
    IRepositorio& i = r();
    assert(!i.updatePendingSlaStatus(201, SituacaoPendencia::TRATADA));
    i.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(i.updatePendingSlaStatus(201, SituacaoPendencia::TRATADA) && !i.hasOpenPending(12));
    i.clear();
}

void unit_IRepositorio_addAlert(void) {
    IRepositorio& i = r();
    assert(i.addAlert(Alerta(3, 201)) && !i.addAlert(Alerta(3, 201)));
    i.clear();
}

void unit_IRepositorio_countActiveByTeam(void) {
    IRepositorio& i = r();
    assert(i.countActiveByTeam(2) == 0);
    i.addOccurrence(Ocorrencia(100, 7, dadosOcorrencia("Rua", Data(2026, 10, 13), Porte::LEVE, 2), SituacaoOcorrencia::CONFIRMADA));
    assert(i.countActiveByTeam(2) == 1);
    i.clear();
}

void unit_IRepositorio_countHeavyByTeamAndDate(void) {
    IRepositorio& i = r();
    i.addOccurrence(Ocorrencia(100, 7, dadosOcorrencia("Rua", Data(2026, 10, 13), Porte::PESADO, 2), SituacaoOcorrencia::CONFIRMADA));
    assert(i.countHeavyByTeamAndDate(2, Data(2026, 10, 13)) == 1);
    i.clear();
}

void unit_IRepositorio_findUser(void) {
    assert(r().findUser(100) == 0);
}

void unit_IRepositorio_findOccurrence(void) {
    assert(r().findOccurrence(100) == 0);
}

void unit_IRepositorio_findPendingSla(void) {
    assert(r().findPendingSla(201) == 0);
}

void unit_IRepositorio_findExecution(void) {
    assert(r().findExecution(12) == 0);
}

void unit_IRepositorio_teamExists(void) {
    IRepositorio& i = r();
    assert(!i.teamExists(2));
    i.addUser(Usuario(100, DadosUsuario("Carlos", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2)));
    assert(i.teamExists(2));
    i.clear();
}

void unit_IRepositorio_hasActiveService(void) {
    IRepositorio& i = r();
    assert(!i.hasActiveService("Rua", "Pavimentacao"));
    i.addOccurrence(Ocorrencia(100, 7, dadosOcorrencia("Rua", Data(2026, 10, 13), Porte::LEVE, 2), SituacaoOcorrencia::CONFIRMADA));
    assert(i.hasActiveService("Rua", "Pavimentacao"));
    i.clear();
}

void unit_IRepositorio_hasOpenPending(void) {
    IRepositorio& i = r();
    assert(!i.hasOpenPending(12));
    i.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(i.hasOpenPending(12));
    i.clear();
}

void unit_IRepositorio_setStorage(void) {
    IRepositorio& i = r();
    AcessoDadosMemoria fechado(false);
    assert(!i.setStorage(&fechado));  // banco que não abriu é recusado

    AcessoDadosMemoria db;
    assert(i.setStorage(&db));
    i.addUser(Usuario(i.newId(), DadosUsuario("Ana", Data(1990, 1, 1), "Comunidade", Papel::CIDADAO)));
    assert(db.usuarios().listar().size() == 1 && db.usuarios().listar()[0].nome == "Ana");

    // reconectar o mesmo banco recarrega o que foi gravado
    i.setStorage(0);
    i.clear();
    assert(i.users().empty() && i.setStorage(&db) && i.users().size() == 1);
    assert(i.setStorage(0));
    i.clear();
}

void unit_IRepositorio_storage(void) {
    IRepositorio& i = r();
    assert(i.storage() == 0);
    AcessoDadosMemoria db;
    i.setStorage(&db);
    assert(i.storage() == &db);
    i.setStorage(0);
    assert(i.storage() == 0);
}

void run_unit_tests_IRepositorio(void) {
    unit_IRepositorio_constructor();
    unit_IRepositorio_destructor();
    unit_IRepositorio_clear();
    unit_IRepositorio_newId();
    unit_IRepositorio_setStorage();
    unit_IRepositorio_storage();
    unit_IRepositorio_users();
    unit_IRepositorio_occurrences();
    unit_IRepositorio_executions();
    unit_IRepositorio_pendingSlas();
    unit_IRepositorio_alerts();
    unit_IRepositorio_addUser();
    unit_IRepositorio_addOccurrence();
    unit_IRepositorio_updateOccurrenceStatus();
    unit_IRepositorio_addExecution();
    unit_IRepositorio_addPendingSla();
    unit_IRepositorio_updatePendingSlaStatus();
    unit_IRepositorio_addAlert();
    unit_IRepositorio_countActiveByTeam();
    unit_IRepositorio_countHeavyByTeamAndDate();
    unit_IRepositorio_findUser();
    unit_IRepositorio_findOccurrence();
    unit_IRepositorio_findPendingSla();
    unit_IRepositorio_findExecution();
    unit_IRepositorio_teamExists();
    unit_IRepositorio_hasActiveService();
    unit_IRepositorio_hasOpenPending();
    aprovado("IRepositorio", 27);
}
