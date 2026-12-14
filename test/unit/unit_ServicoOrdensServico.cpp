#undef NDEBUG
#include <cassert>
#include <cmath>

#include "unit_ServicoOrdensServico.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "i_repositorio.h"
#include "servico_ordens_servico.h"

// As ocorrências são gravadas direto no Repositorio (sem passar pelo
// ServicoOcorrencias), para testar o ServicoOrdensServico isoladamente.
// Os métodos privados prepare(), commit() e history() são cobertos pelos testes
// de record() e query(), que são os únicos caminhos que os chamam.

namespace {

/**
 * Grava uma ocorrência Confirmada.
 * Entradas: cidadão, endereço, data, horário de abertura, equipe e porte.
 * Saída: protocolo gerado.
 */
int abrir(const Usuario& cidadao, const std::string& local, const Data& data, const std::string& horario,
          int equipe, const std::string& porte = Porte::LEVE) {
    IRepositorio& r = repositorio();
    int id = r.newId();
    r.addOccurrence(Ocorrencia(id, cidadao.id(),
                               dadosOcorrencia(local, data, porte, equipe, "Pavimentacao", "buraco.jpg", horario),
                               SituacaoOcorrencia::CONFIRMADA));
    return id;
}

/** Entradas: a e b. Saída: true se a diferença for menor que 1e-6. */
bool igual(double a, double b) { return std::fabs(a - b) < 1e-6; }

/** Entrada: protocolo. Saída: situação atual da ocorrência. */
std::string situacao(int idOc) { return repositorio().findOccurrence(idOc)->status(); }

}  // namespace

void unit_ServicoOrdensServico_constructor(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    assert(s.listPending(2, 1).empty());  // sem sessões
    int id = s.add(c.sCarlos);
    assert(id > 0);
}

void unit_ServicoOrdensServico_destructor(void) {
    CenarioTeste c;
    IServicoOrdensServico* s = new ServicoOrdensServico();
    s->add(c.sCarlos);
    delete s;  // pela interface; não destrói a Sessao
    assert(c.sCarlos.valid());
}

void unit_ServicoOrdensServico_listPending(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int a = abrir(c.joao, "Rua A", Data(2026, 10, 13), "10:15", 2);
    abrir(c.joao, "Rua B", Data(2026, 10, 14), "10:15", 2);
    abrir(c.maria, "Rua C", Data(2026, 10, 14), "10:15", 3);
    repositorio().updateOccurrenceStatus(a, SituacaoOcorrencia::REALIZADA);
    int idCarlos = s.add(c.sCarlos), idMarina = s.add(c.sMarina), idJoao = s.add(c.sJoao);
    assert(s.listPending(2, idCarlos).size() == 1);  // só as Confirmadas da própria equipe
    assert(s.listPending(3, idCarlos).empty());      // outra equipe: vazia
    assert(s.listPending(3, idMarina).size() == 1);  // Gestor vê qualquer equipe
    assert(s.listPending(2, idJoao).empty());        // Cidadão: sem acesso
}

void unit_ServicoOrdensServico_record(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idCarlos = s.add(c.sCarlos), idPedro = s.add(c.sPedro);
    int oc12 = abrir(c.joao, "Rua Treze, 23", Data(2026, 10, 13), "10:15", 2);

    // exclusividade: a equipe 3 não registra execução de ocorrência da equipe 2
    assert(!s.record(oc12, ExecucaoOS(oc12, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "14:15"), idPedro));

    // CT-01: reparo às 14:15 com foto -> grava e a ocorrência passa a Realizada
    assert(s.record(oc12, ExecucaoOS(oc12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg", Data(2026, 10, 13), "14:15"), idCarlos));
    assert(situacao(oc12) == SituacaoOcorrencia::REALIZADA);
    const ExecucaoOS* gravada = repositorio().findExecution(oc12);
    assert(gravada && gravada->teamId() == 2 && gravada->status() == SituacaoExecucao::CONCLUIDA);
    assert(repositorio().countActiveByTeam(2) == 0);  // liberou a vaga da equipe

    // CT-02: segunda execução da mesma ocorrência -> recusada, registro anterior mantido
    assert(!s.record(oc12, ExecucaoOS(oc12, SituacaoExecucao::IMPEDIDA, "foto.jpg"), idCarlos));
    assert(situacao(oc12) == SituacaoOcorrencia::REALIZADA && repositorio().executions().size() == 1);

    // demais recusas
    int oc13 = abrir(c.joao, "Rua B", Data(2026, 10, 13), "10:15", 2);
    assert(!s.record(oc13, ExecucaoOS(oc13, SituacaoExecucao::CONCLUIDA, ""), idCarlos));        // foto vazia
    assert(!s.record(oc13, ExecucaoOS(oc13, "Feita", "f.jpg"), idCarlos));                       // situação inválida
    assert(!s.record(oc13, ExecucaoOS(oc13, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "09:00"), idCarlos));  // antes da abertura
    assert(!s.record(oc13, ExecucaoOS(oc13, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 13), "xx"), idCarlos));     // horário inválido
    assert(!s.record(oc13, ExecucaoOS(oc12, SituacaoExecucao::CONCLUIDA, "f.jpg"), idCarlos));   // ids divergentes
    assert(!s.record(999999, ExecucaoOS(999999, SituacaoExecucao::CONCLUIDA, "f.jpg"), idCarlos));  // inexistente
    int idMarina = s.add(c.sMarina);
    assert(!s.record(oc13, ExecucaoOS(oc13, SituacaoExecucao::CONCLUIDA, "f.jpg"), idMarina));  // só Equipe de Campo
    assert(situacao(oc13) == SituacaoOcorrencia::CONFIRMADA);

    // depois de 48 h o serviço decide "Concluida com Atraso"; Impedida vira Impedida
    assert(s.record(oc13, ExecucaoOS(oc13, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 16), "10:15"), idCarlos));
    assert(repositorio().findExecution(oc13)->status() == SituacaoExecucao::CONCLUIDA_ATRASO);
    int oc14 = abrir(c.joao, "Rua C", Data(2026, 10, 13), "10:15", 2);
    assert(s.record(oc14, ExecucaoOS(oc14, SituacaoExecucao::IMPEDIDA, "poste.jpg", Data(2026, 10, 13), "11:00"), idCarlos));
    assert(situacao(oc14) == SituacaoOcorrencia::IMPEDIDA);

    // sem data/hora: o reparo é registrado "agora"
    int oc15 = abrir(c.joao, "Rua D", Data(2026, 1, 2), "08:00", 2);
    assert(s.record(oc15, ExecucaoOS(oc15, SituacaoExecucao::CONCLUIDA, "f.jpg"), idCarlos));
    assert(repositorio().findExecution(oc15)->recordedAt() > 0);
}

void unit_ServicoOrdensServico_recordLote(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idCarlos = s.add(c.sCarlos);
    int a = abrir(c.joao, "Rua A", Data(2026, 10, 13), "10:15", 2);
    int b = abrir(c.joao, "Rua B", Data(2026, 10, 13), "10:15", 2);

    Colecao<ExecucaoOS> comInvalida;  // tudo ou nada
    comInvalida.add(ExecucaoOS(a, SituacaoExecucao::CONCLUIDA, "a.jpg", Data(2026, 10, 13), "12:00"));
    comInvalida.add(ExecucaoOS(b, SituacaoExecucao::CONCLUIDA, "", Data(2026, 10, 13), "12:00"));
    assert(!s.record(2, comInvalida, idCarlos) && repositorio().executions().empty());

    Colecao<ExecucaoOS> repetida;
    repetida.add(ExecucaoOS(a, SituacaoExecucao::CONCLUIDA, "a.jpg", Data(2026, 10, 13), "12:00"));
    repetida.add(ExecucaoOS(a, SituacaoExecucao::IMPEDIDA, "a.jpg", Data(2026, 10, 13), "12:00"));
    assert(!s.record(2, repetida, idCarlos));                // mesma ocorrência duas vezes no lote
    assert(!s.record(2, Colecao<ExecucaoOS>(), idCarlos));   // lote vazio

    Colecao<ExecucaoOS> valido;
    valido.add(ExecucaoOS(a, SituacaoExecucao::CONCLUIDA, "a.jpg", Data(2026, 10, 13), "12:00"));
    valido.add(ExecucaoOS(b, SituacaoExecucao::IMPEDIDA, "b.jpg", Data(2026, 10, 13), "12:00"));
    assert(!s.record(3, valido, idCarlos));  // equipe diferente da sessão
    assert(s.record(2, valido, idCarlos));
    assert(repositorio().executions().size() == 2);
    assert(situacao(a) == SituacaoOcorrencia::REALIZADA && situacao(b) == SituacaoOcorrencia::IMPEDIDA);
}

void unit_ServicoOrdensServico_resolutionTime(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idCarlos = s.add(c.sCarlos), idMarina = s.add(c.sMarina), idPedro = s.add(c.sPedro), idJoao = s.add(c.sJoao);
    int oc12 = abrir(c.joao, "Rua Treze, 23", Data(2026, 10, 13), "10:15", 2);
    int minutos = -1;
    assert(!s.resolutionTime(oc12, minutos, idCarlos) && minutos == -1);  // ainda não concluída

    // CT-01: aberta 10:15, reparo 14:15 -> 240 minutos
    s.record(oc12, ExecucaoOS(oc12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg", Data(2026, 10, 13), "14:15"), idCarlos);
    assert(s.resolutionTime(oc12, minutos, idCarlos) && minutos == 240);
    minutos = 0;
    assert(s.resolutionTime(oc12, minutos, idMarina) && minutos == 240);  // Gestor também vê

    minutos = -1;
    assert(!s.resolutionTime(oc12, minutos, idPedro) && minutos == -1);  // outra equipe
    assert(!s.resolutionTime(oc12, minutos, idJoao) && minutos == -1);   // Cidadão

    int impedida = abrir(c.joao, "Rua B", Data(2026, 10, 13), "10:15", 2);
    s.record(impedida, ExecucaoOS(impedida, SituacaoExecucao::IMPEDIDA, "f.jpg", Data(2026, 10, 13), "11:00"), idCarlos);
    assert(!s.resolutionTime(impedida, minutos, idCarlos));  // Impedida não tem tempo de resolução
}

void unit_ServicoOrdensServico_queryHistorico(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idCarlos = s.add(c.sCarlos), idPedro = s.add(c.sPedro), idJoao = s.add(c.sJoao), idMarina = s.add(c.sMarina);
    int o12 = abrir(c.joao, "Rua A", Data(2026, 10, 5), "10:15", 2);
    int o20 = abrir(c.maria, "Rua B", Data(2026, 10, 6), "10:15", 2);
    int o30 = abrir(c.joao, "Rua C", Data(2026, 11, 2), "10:15", 2);
    s.record(o12, ExecucaoOS(o12, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 5), "12:15"), idCarlos);
    s.record(o20, ExecucaoOS(o20, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 6), "12:15"), idCarlos);
    s.record(o30, ExecucaoOS(o30, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 11, 2), "12:15"), idCarlos);

    FiltroHistorico outubro(Data(2026, 10, 1), Data(2026, 10, 31));
    Colecao<ExecucaoOS> doJoao = s.query(outubro, idJoao);  // Cidadão: só os próprios, no período
    assert(doJoao.size() == 1 && doJoao.at(0).occurrenceId() == o12);
    assert(s.query(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), c.maria.id()), idJoao).empty());  // CT-02
    assert(s.query(FiltroHistorico(Data(), Data(), 0, 2), idJoao).empty());  // Cidadão não filtra equipe
    assert(s.query(FiltroHistorico(), idCarlos).size() == 3);   // Equipe: a própria
    assert(s.query(FiltroHistorico(), idPedro).empty());
    assert(s.query(FiltroHistorico(Data(), Data(), 0, 2), idPedro).empty());  // outra equipe
    assert(s.query(FiltroHistorico(Data(), Data(), c.maria.id()), idMarina).size() == 1);  // Gestor: qualquer
    assert(s.query(outubro, 999999).empty());
}

void unit_ServicoOrdensServico_slaPercentage(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idCarlos = s.add(c.sCarlos), idJoao = s.add(c.sJoao), idMarina = s.add(c.sMarina);
    // CT-01: João tem 4 OS em outubro; 3 no prazo e 1 depois de 48 h
    int o12 = abrir(c.joao, "Rua A", Data(2026, 10, 5), "10:15", 2);
    int o13 = abrir(c.joao, "Rua B", Data(2026, 10, 6), "10:15", 2);
    int o14 = abrir(c.joao, "Rua C", Data(2026, 10, 7), "10:15", 2);
    int o15 = abrir(c.joao, "Rua D", Data(2026, 10, 8), "10:15", 2);
    s.record(o12, ExecucaoOS(o12, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 5), "12:15"), idCarlos);   //  2 h
    s.record(o13, ExecucaoOS(o13, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 6), "20:15"), idCarlos);   // 10 h
    s.record(o14, ExecucaoOS(o14, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 8), "16:15"), idCarlos);   // 30 h
    s.record(o15, ExecucaoOS(o15, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 10), "22:15"), idCarlos);  // 60 h
    FiltroHistorico outubro(Data(2026, 10, 1), Data(2026, 10, 31));
    double perc = -1;
    assert(s.slaPercentage(outubro, perc, idJoao) && igual(perc, 75.0));

    // CT-02: João pedindo outro cidadão -> false e a saída não muda
    double antes = perc;
    assert(!s.slaPercentage(FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), c.maria.id()), perc, idJoao));
    assert(igual(perc, antes));
    assert(!s.slaPercentage(FiltroHistorico(Data(2026, 12, 1), Data(2026, 12, 31)), perc, idMarina));  // sem execuções
    assert(s.slaPercentage(FiltroHistorico(), perc, idMarina) && igual(perc, 75.0));
}

void unit_ServicoOrdensServico_generatePendingAlerts(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idSistema = s.add(c.sSistema), idMarina = s.add(c.sMarina), idCarlos = s.add(c.sCarlos);
    assert(!s.generatePendingAlerts(idMarina));  // só a sessão do Sistema

    // ocorrência da equipe 2 aberta em 2026-01-02: prazo de 48 h vencido
    int vencida = abrir(c.joao, "Rua Treze, 23", Data(2026, 1, 2), "10:15", 2);
    int noPrazo = abrir(c.joao, "Rua Nova, 7", Data(2999, 1, 10), "10:15", 2);
    assert(s.generatePendingAlerts(idSistema));
    assert(repositorio().pendingSlas().size() == 1 && repositorio().hasOpenPending(vencida));
    assert(!repositorio().hasOpenPending(noPrazo));
    assert(repositorio().alerts().size() == 1 && repositorio().alerts()[0].recipientId() == c.marina.id());

    // CT-02: rodar de novo não duplica pendência nem alerta
    assert(s.generatePendingAlerts(idSistema));
    assert(repositorio().pendingSlas().size() == 1 && repositorio().alerts().size() == 1);

    // pendência de sistema externo (equipe 3, sem Gestor) não gera alerta para ninguém
    repositorio().addPendingSla(PendenciaSLA(repositorio().newId(), noPrazo, 3));
    assert(s.generatePendingAlerts(idSistema) && repositorio().alerts().size() == 1);

    // atendida -> pendência vira Tratada
    int idPend = repositorio().pendingSlas()[0].id();
    s.record(vencida, ExecucaoOS(vencida, SituacaoExecucao::CONCLUIDA, "f.jpg"), idCarlos);
    assert(s.generatePendingAlerts(idSistema));
    assert(repositorio().findPendingSla(idPend)->status() == SituacaoPendencia::TRATADA);
}

void unit_ServicoOrdensServico_queryAlertas(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idSistema = s.add(c.sSistema), idMarina = s.add(c.sMarina), idCarlos = s.add(c.sCarlos), idJoao = s.add(c.sJoao);
    int vencida = abrir(c.joao, "Rua Treze, 23", Data(2026, 1, 2), "10:15", 2);
    s.generatePendingAlerts(idSistema);

    // CT-01: Marina (Gestora da equipe 2) recebe 1 alerta da pendência
    Colecao<Alerta> alertas = s.query(FiltroAlerta(), idMarina);
    assert(alertas.size() == 1 && alertas.at(0).recipientId() == c.marina.id());
    assert(repositorio().findPendingSla(alertas.at(0).pendingSlaId())->occurrenceId() == vencida);
    assert(s.query(FiltroAlerta(), idJoao).empty());  // cada um vê só os seus

    // CT-02: tratada -> a coleção volta vazia
    s.record(vencida, ExecucaoOS(vencida, SituacaoExecucao::CONCLUIDA, "f.jpg"), idCarlos);
    s.generatePendingAlerts(idSistema);
    assert(s.query(FiltroAlerta(), idMarina).empty());
    assert(s.query(FiltroAlerta(), 999999).empty());
}

void unit_ServicoOrdensServico_pendingSla(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int idSistema = s.add(c.sSistema), idMarina = s.add(c.sMarina), idCarlos = s.add(c.sCarlos);
    int idPedro = s.add(c.sPedro), idJoao = s.add(c.sJoao), idAdmin = s.add(c.sAdmin);
    int vencida = abrir(c.joao, "Rua Treze, 23", Data(2026, 1, 2), "10:15", 2);
    s.generatePendingAlerts(idSistema);
    int idPend = s.query(FiltroAlerta(), idMarina).at(0).pendingSlaId();

    PendenciaSLA p;
    assert(s.pendingSla(idPend, p, idMarina));  // Gestor: o detalhe do alerta
    assert(p.id() == idPend && p.occurrenceId() == vencida && p.teamId() == 2);
    PendenciaSLA q;
    assert(s.pendingSla(idPend, q, idAdmin) && q.id() == idPend);    // Administrador
    assert(s.pendingSla(idPend, q, idCarlos) && q.teamId() == 2);    // Equipe 2: a própria
    PendenciaSLA intacta(7, 7, 7);
    assert(!s.pendingSla(idPend, intacta, idPedro) && intacta.id() == 7);  // outra equipe: não muda
    assert(!s.pendingSla(idPend, intacta, idJoao) && intacta.id() == 7);   // Cidadão
    assert(!s.pendingSla(999999, intacta, idMarina) && intacta.id() == 7); // inexistente
    assert(!s.pendingSla(idPend, intacta, 999999));                        // sessão inexistente
}

void unit_ServicoOrdensServico_setSlaHours(void) {
    CenarioTeste c;
    ServicoOrdensServico s;
    int id = s.add(c.sCarlos);
    assert(!s.setSlaHours(0) && !s.setSlaHours(-5) && s.slaHours() == Sla::HORAS);  // recusa e mantém

    // aberta 13/10 10:15 e executada 15/10 11:15 = 49 h depois
    int a = abrir(c.joao, "Rua A", Data(2026, 10, 13), "10:15", 2);
    assert(s.record(a, ExecucaoOS(a, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 15), "11:15"), id));
    assert(repositorio().findExecution(a)->status() == SituacaoExecucao::CONCLUIDA_ATRASO);  // 49 h > 48 h

    // com prazo de 72 h a mesma execução fica dentro do SLA
    assert(s.setSlaHours(72) && s.slaHours() == 72);
    int b = abrir(c.joao, "Rua B", Data(2026, 10, 13), "10:15", 2);
    assert(s.record(b, ExecucaoOS(b, SituacaoExecucao::CONCLUIDA, "f.jpg", Data(2026, 10, 15), "11:15"), id));
    assert(repositorio().findExecution(b)->status() == SituacaoExecucao::CONCLUIDA);
}

void unit_ServicoOrdensServico_slaHours(void) {
    ServicoOrdensServico s;
    assert(s.slaHours() == 48);  // padrão do DER
    s.setSlaHours(24);
    assert(s.slaHours() == 24);
}

void run_unit_tests_ServicoOrdensServico(void) {
    unit_ServicoOrdensServico_constructor();
    unit_ServicoOrdensServico_destructor();
    unit_ServicoOrdensServico_listPending();
    unit_ServicoOrdensServico_record();
    unit_ServicoOrdensServico_recordLote();
    unit_ServicoOrdensServico_resolutionTime();
    unit_ServicoOrdensServico_queryHistorico();
    unit_ServicoOrdensServico_slaPercentage();
    unit_ServicoOrdensServico_generatePendingAlerts();
    unit_ServicoOrdensServico_queryAlertas();
    unit_ServicoOrdensServico_pendingSla();
    unit_ServicoOrdensServico_setSlaHours();
    unit_ServicoOrdensServico_slaHours();
    aprovado("ServicoOrdensServico", 13);
}
