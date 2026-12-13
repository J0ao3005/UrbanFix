#undef NDEBUG
#include <cassert>
#if __cplusplus >= 201103L
#include <type_traits>
#endif

#include "unit_IServicoOrdensServico.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "fabrica.h"
#include "i_repositorio.h"
#include "servico_ordens_servico.h"

// Testes da INTERFACE IServicoOrdensServico: criação pela fábrica e uso somente pela
// interface (inclusive pelas duas interfaces Consulta que ela estende).

namespace {
/** Grava uma ocorrência Confirmada da equipe 2 aberta às 10:15. Entradas: cidadão, endereço, data. Saída: protocolo. */
int abrir(const Usuario& cidadao, const std::string& local, const Data& data) {
    IRepositorio& r = repositorio();
    int id = r.newId();
    r.addOccurrence(Ocorrencia(id, cidadao.id(), dadosOcorrencia(local, data, Porte::LEVE, 2), SituacaoOcorrencia::CONFIRMADA));
    return id;
}
}  // namespace

void unit_IServicoOrdensServico_constructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::is_abstract<IServicoOrdensServico>::value, "IServicoOrdensServico deve ser abstrata");
    static_assert(std::is_base_of<IServico, IServicoOrdensServico>::value, "estende IServico");
    static_assert(std::is_base_of<Consulta<ExecucaoOS, FiltroHistorico>, IServicoOrdensServico>::value, "histórico");
    static_assert(std::is_base_of<Consulta<Alerta, FiltroAlerta>, IServicoOrdensServico>::value, "alertas");
    static_assert(std::is_base_of<IServicoOrdensServico, ServicoOrdensServico>::value, "implementação");
#endif
    IServicoOrdensServico* s = criarServicoOrdensServico();
    assert(s != 0 && dynamic_cast<ServicoOrdensServico*>(s) != 0);
    delete s;
}

void unit_IServicoOrdensServico_destructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::has_virtual_destructor<IServicoOrdensServico>::value, "destrutor virtual");
#endif
    IServicoOrdensServico* s = criarServicoOrdensServico();
    delete s;
}

void unit_IServicoOrdensServico_listPending(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    abrir(c.joao, "Rua A", Data(2026, 10, 13));
    assert(s->listPending(2, s->add(c.sCarlos)).size() == 1);
    delete s;
}

void unit_IServicoOrdensServico_record(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int id = s->add(c.sCarlos);
    int oc = abrir(c.joao, "Rua A", Data(2026, 10, 13));
    assert(s->record(oc, ExecucaoOS(oc, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "14:15"), id));
    assert(!s->record(oc, ExecucaoOS(oc, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "15:00"), id));
    delete s;
}

void unit_IServicoOrdensServico_recordLote(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int id = s->add(c.sCarlos);
    int oc = abrir(c.joao, "Rua A", Data(2026, 10, 13));
    Colecao<ExecucaoOS> lote;
    lote.add(ExecucaoOS(oc, SituacaoExecucao::IMPEDIDA, "f.jpg", Data(2026, 10, 13), "11:00"));
    assert(s->record(2, lote, id));
    delete s;
}

void unit_IServicoOrdensServico_resolutionTime(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int id = s->add(c.sCarlos);
    int oc = abrir(c.joao, "Rua A", Data(2026, 10, 13));
    s->record(oc, ExecucaoOS(oc, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "14:15"), id);
    int minutos = 0;
    assert(s->resolutionTime(oc, minutos, id) && minutos == 240);
    delete s;
}

void unit_IServicoOrdensServico_queryHistorico(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int idCarlos = s->add(c.sCarlos), idJoao = s->add(c.sJoao);
    int oc = abrir(c.joao, "Rua A", Data(2026, 10, 13));
    s->record(oc, ExecucaoOS(oc, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "14:15"), idCarlos);
    assert(s->query(FiltroHistorico(), idJoao).size() == 1);  // o tipo do filtro escolhe a consulta
    Consulta<ExecucaoOS, FiltroHistorico>& historico = *s;
    assert(historico.query(FiltroHistorico(), idJoao).size() == 1);
    delete s;
}

void unit_IServicoOrdensServico_slaPercentage(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int idCarlos = s->add(c.sCarlos), idJoao = s->add(c.sJoao);
    int oc = abrir(c.joao, "Rua A", Data(2026, 10, 13));
    s->record(oc, ExecucaoOS(oc, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "14:15"), idCarlos);
    double perc = 0;
    assert(s->slaPercentage(FiltroHistorico(), perc, idJoao) && perc > 99.9);
    delete s;
}

void unit_IServicoOrdensServico_generatePendingAlerts(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    abrir(c.joao, "Rua A", Data(2026, 1, 2));  // vencida
    assert(!s->generatePendingAlerts(s->add(c.sMarina)));
    assert(s->generatePendingAlerts(s->add(c.sSistema)));
    assert(repositorio().pendingSlas().size() == 1);
    delete s;
}

void unit_IServicoOrdensServico_queryAlertas(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    abrir(c.joao, "Rua A", Data(2026, 1, 2));
    s->generatePendingAlerts(s->add(c.sSistema));
    int idMarina = s->add(c.sMarina);
    assert(s->query(FiltroAlerta(), idMarina).size() == 1);
    Consulta<Alerta, FiltroAlerta>& alertas = *s;
    assert(alertas.query(FiltroAlerta(), idMarina).size() == 1);
    delete s;
}

void unit_IServicoOrdensServico_pendingSla(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int oc = abrir(c.joao, "Rua A", Data(2026, 1, 2));
    s->generatePendingAlerts(s->add(c.sSistema));
    int idMarina = s->add(c.sMarina);
    PendenciaSLA p;
    assert(s->pendingSla(s->query(FiltroAlerta(), idMarina).at(0).pendingSlaId(), p, idMarina));
    assert(p.occurrenceId() == oc);
    delete s;
}

void unit_IServicoOrdensServico_setSlaHours(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = criarServicoOrdensServico();
    int id = s->add(c.sCarlos);
    assert(!s->setSlaHours(0) && s->setSlaHours(24));
    int oc = abrir(c.joao, "Rua A", Data(2026, 10, 13));  // aberta às 10:15
    // 26 h depois: dentro de 48 h, mas fora do prazo de 24 h escolhido
    assert(s->record(oc, ExecucaoOS(oc, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 14), "12:15"), id));
    assert(repositorio().findExecution(oc)->status() == SituacaoExecucao::CONCLUIDA_ATRASO);
    delete s;
}

void unit_IServicoOrdensServico_slaHours(void) {
    IServicoOrdensServico* s = criarServicoOrdensServico();
    assert(s->slaHours() == 48);
    s->setSlaHours(12);
    assert(s->slaHours() == 12);
    delete s;
}

void run_unit_tests_IServicoOrdensServico(void) {
    unit_IServicoOrdensServico_constructor();
    unit_IServicoOrdensServico_destructor();
    unit_IServicoOrdensServico_listPending();
    unit_IServicoOrdensServico_record();
    unit_IServicoOrdensServico_recordLote();
    unit_IServicoOrdensServico_resolutionTime();
    unit_IServicoOrdensServico_queryHistorico();
    unit_IServicoOrdensServico_slaPercentage();
    unit_IServicoOrdensServico_generatePendingAlerts();
    unit_IServicoOrdensServico_queryAlertas();
    unit_IServicoOrdensServico_pendingSla();
    unit_IServicoOrdensServico_setSlaHours();
    unit_IServicoOrdensServico_slaHours();
    aprovado("IServicoOrdensServico", 13);
}
