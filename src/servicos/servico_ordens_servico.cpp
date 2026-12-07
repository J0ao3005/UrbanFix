#include "servico_ordens_servico.h"

#include <vector>

#include "constantes.h"
#include "i_repositorio.h"
#include "utilitarios.h"

// Construtor padrão.
ServicoOrdensServico::ServicoOrdensServico() : IServico(), IServicoOrdensServico(), Servico() {}

// Destrutor.
ServicoOrdensServico::~ServicoOrdensServico() {}

// ------------------------------------------------------------------ fila

// Ocorrências Confirmadas da equipe, respeitando o escopo do papel.
Colecao<Ocorrencia> ServicoOrdensServico::listPending(int idEquipe, int idSessao) const {
    Colecao<Ocorrencia> resultado;
    const Usuario* u = user(idSessao);
    if (!u) return resultado;
    bool equipe = u->role() == Papel::EQUIPE_CAMPO;
    if (!equipe && !visaoTotal(u->role())) return resultado;
    if (equipe && idEquipe != u->teamId()) return resultado;

    const std::vector<Ocorrencia>& lista = repositorio().occurrences();
    for (size_t i = 0; i < lista.size(); ++i)
        if (lista[i].teamId() == idEquipe && lista[i].status() == SituacaoOcorrencia::CONFIRMADA)
            resultado.add(lista[i]);
    return resultado;
}

// ------------------------------------------------------------------ execução

// Valida a execução e monta a versão final (situação decidida pelo prazo).
bool ServicoOrdensServico::prepare(const Usuario& equipe, int idOc, const ExecucaoOS& exec,
                                   ExecucaoOS& pronta) const {
    const IRepositorio& repo = repositorio();
    if (exec.occurrenceId() != idOc) return false;

    const Ocorrencia* oc = repo.findOccurrence(idOc);
    if (!oc) return false;
    if (oc->teamId() != equipe.teamId()) return false;                 // exclusividade da equipe
    if (oc->status() != SituacaoOcorrencia::CONFIRMADA) return false;
    if (repo.findExecution(idOc)) return false;                         // uma execução por ocorrência

    const std::string sit = exec.status();
    if (!situacaoExecucaoValida(sit)) return false;
    bool impedida = sit == SituacaoExecucao::IMPEDIDA;
    if (exec.proofPhoto().empty()) return false;

    // instante do reparo: informado pela equipe ou "agora"
    std::time_t quando;
    if (exec.date().isNull() && exec.time().empty()) {
        quando = Data::now();
    } else {
        quando = Data::timestamp(exec.date(), exec.time());
        if (quando < 0) return false;
    }

    std::time_t abertura, prazo;
    oc->details().limitTime(0, abertura);
    oc->details().limitTime(Sla::HORAS, prazo);
    if (quando < abertura) return false;

    // situação final decidida pelo serviço
    std::string final_ = impedida ? SituacaoExecucao::IMPEDIDA
                                  : (quando <= prazo ? SituacaoExecucao::CONCLUIDA
                                                     : SituacaoExecucao::CONCLUIDA_ATRASO);
    pronta = ExecucaoOS(idOc, final_, exec.proofPhoto(), exec.date(), exec.time());
    pronta.attach(oc->teamId(), quando);
    return true;
}

// Grava a execução e atualiza a ocorrência (libera a vaga da equipe).
void ServicoOrdensServico::commit(const ExecucaoOS& pronta) {
    IRepositorio& repo = repositorio();
    repo.addExecution(pronta);
    const std::string nova = pronta.status() == SituacaoExecucao::IMPEDIDA
                                 ? SituacaoOcorrencia::IMPEDIDA
                                 : SituacaoOcorrencia::REALIZADA;
    repo.updateOccurrenceStatus(pronta.occurrenceId(), nova);
}

// Registro individual.
bool ServicoOrdensServico::record(int idOc, const ExecucaoOS& exec, int idSessao) {
    const Usuario* u = user(idSessao);
    if (!u || u->role() != Papel::EQUIPE_CAMPO) return false;
    ExecucaoOS pronta;
    if (!prepare(*u, idOc, exec, pronta)) return false;
    commit(pronta);
    return true;
}

// Registro em lote: valida tudo antes de gravar.
bool ServicoOrdensServico::record(int idEq, const Colecao<ExecucaoOS>& lista, int idSessao) {
    const Usuario* u = user(idSessao);
    if (!u || u->role() != Papel::EQUIPE_CAMPO || u->teamId() != idEq) return false;
    if (lista.empty()) return false;

    // fase 1: valida (inclusive ocorrência repetida dentro do lote)
    std::vector<ExecucaoOS> prontas;
    for (Iterador<ExecucaoOS> it = lista.iterator(); it.hasNext();) {
        const ExecucaoOS& e = it.next();
        for (size_t j = 0; j < prontas.size(); ++j)
            if (prontas[j].occurrenceId() == e.occurrenceId()) return false;
        ExecucaoOS pronta;
        if (!prepare(*u, e.occurrenceId(), e, pronta)) return false;
        prontas.push_back(pronta);
    }
    // fase 2: grava
    for (size_t i = 0; i < prontas.size(); ++i) commit(prontas[i]);
    return true;
}

// Minutos entre a abertura e a conclusão.
bool ServicoOrdensServico::resolutionTime(int idOc, int& minutos, int idSessao) const {
    const Usuario* u = user(idSessao);
    if (!u) return false;
    const IRepositorio& repo = repositorio();
    const Ocorrencia* oc = repo.findOccurrence(idOc);
    const ExecucaoOS* ex = repo.findExecution(idOc);
    if (!oc || !ex || ex->status() == SituacaoExecucao::IMPEDIDA) return false;

    const std::string papel = u->role();
    bool permitido = visaoTotal(papel) || (papel == Papel::EQUIPE_CAMPO && oc->teamId() == u->teamId());
    if (!permitido) return false;

    std::time_t abertura;
    oc->details().limitTime(0, abertura);
    minutos = static_cast<int>((ex->recordedAt() - abertura) / 60);
    return true;
}

// ------------------------------------------------------------------ histórico e SLA

// Histórico com os limites de visibilidade do papel.
Colecao<ExecucaoOS> ServicoOrdensServico::history(const FiltroHistorico& f, int idSessao,
                                                  bool& permitido) const {
    Colecao<ExecucaoOS> resultado;
    permitido = false;
    const Usuario* u = user(idSessao);
    if (!u) return resultado;

    const std::string papel = u->role();
    bool cidadao = papel == Papel::CIDADAO;
    bool equipe = papel == Papel::EQUIPE_CAMPO;
    if (!cidadao && !equipe && !visaoTotal(papel)) return resultado;
    if (cidadao && ((f.citizenId() != 0 && f.citizenId() != u->id()) || f.teamId() != 0))
        return resultado;
    if (equipe && f.teamId() != 0 && f.teamId() != u->teamId()) return resultado;
    permitido = true;

    const IRepositorio& repo = repositorio();
    const std::vector<ExecucaoOS>& execucoes = repo.executions();
    for (size_t i = 0; i < execucoes.size(); ++i) {
        const ExecucaoOS& ex = execucoes[i];
        const Ocorrencia* oc = repo.findOccurrence(ex.occurrenceId());
        if (!oc) continue;
        if (cidadao && oc->citizenId() != u->id()) continue;
        if (equipe && ex.teamId() != u->teamId()) continue;
        if (f.citizenId() != 0 && oc->citizenId() != f.citizenId()) continue;
        if (f.teamId() != 0 && ex.teamId() != f.teamId()) continue;
        if (!dentroDoPeriodo(oc->details().date(), f.start(), f.end())) continue;
        resultado.add(ex);
    }
    return resultado;
}

Colecao<ExecucaoOS> ServicoOrdensServico::query(const FiltroHistorico& f, int idSessao) {
    bool permitido;
    return history(f, idSessao, permitido);
}

// Percentual de execuções "Concluida" (no prazo) sobre o total do período.
bool ServicoOrdensServico::slaPercentage(const FiltroHistorico& f, double& perc, int idSessao) {
    bool permitido;
    Colecao<ExecucaoOS> lista = history(f, idSessao, permitido);
    if (!permitido || lista.empty()) return false;
    int dentro = 0;
    for (Iterador<ExecucaoOS> it = lista.iterator(); it.hasNext();)
        if (it.next().status() == SituacaoExecucao::CONCLUIDA) ++dentro;
    perc = dentro * 100.0 / lista.size();
    return true;
}

// ------------------------------------------------------------------ alertas

// Rotina interna: pendências vencidas, pendências tratadas e alertas aos gestores.
bool ServicoOrdensServico::generatePendingAlerts(int idSessao) {
    const Usuario* u = user(idSessao);
    if (!u || u->role() != Papel::SISTEMA) return false;
    IRepositorio& repo = repositorio();
    std::time_t agora = Data::now();

    // 1) ocorrências vencidas viram pendências (índices: o vetor pode crescer no laço)
    for (size_t i = 0; i < repo.occurrences().size(); ++i) {
        const Ocorrencia& oc = repo.occurrences()[i];
        std::time_t prazo;
        if (oc.status() == SituacaoOcorrencia::CONFIRMADA && oc.details().limitTime(Sla::HORAS, prazo) &&
            prazo < agora && !repo.hasOpenPending(oc.id()))
            repo.addPendingSla(PendenciaSLA(repo.newId(), oc.id(), oc.teamId()));
    }

    // 2) pendências cuja ocorrência foi atendida ficam tratadas
    for (size_t i = 0; i < repo.pendingSlas().size(); ++i) {
        const PendenciaSLA& p = repo.pendingSlas()[i];
        if (p.status() != SituacaoPendencia::ABERTA) continue;
        const Ocorrencia* oc = repo.findOccurrence(p.occurrenceId());
        if (!oc || oc->status() != SituacaoOcorrencia::CONFIRMADA)
            repo.updatePendingSlaStatus(p.id(), SituacaoPendencia::TRATADA);
    }

    // 3) um alerta por Gestor da equipe; addAlert não duplica
    for (size_t p = 0; p < repo.pendingSlas().size(); ++p) {
        const PendenciaSLA& pend = repo.pendingSlas()[p];
        if (pend.status() != SituacaoPendencia::ABERTA) continue;
        for (size_t i = 0; i < repo.users().size(); ++i) {
            const Usuario& g = repo.users()[i];
            if (g.role() == Papel::GESTOR && g.teamId() == pend.teamId())
                repo.addAlert(Alerta(g.id(), pend.id()));
        }
    }
    return true;
}

// Alertas do usuário em sessão ligados a pendências abertas.
Colecao<Alerta> ServicoOrdensServico::query(const FiltroAlerta&, int idSessao) {
    Colecao<Alerta> resultado;
    const Usuario* u = user(idSessao);
    if (!u) return resultado;
    const IRepositorio& repo = repositorio();
    const std::vector<Alerta>& alertas = repo.alerts();
    for (size_t i = 0; i < alertas.size(); ++i) {
        if (alertas[i].recipientId() != u->id()) continue;
        const PendenciaSLA* p = repo.findPendingSla(alertas[i].pendingSlaId());
        if (p && p->status() == SituacaoPendencia::ABERTA) resultado.add(alertas[i]);
    }
    return resultado;
}

// Pendência de SLA no escopo do papel (detalhe de alertas).
bool ServicoOrdensServico::pendingSla(int idPendencia, PendenciaSLA& pendencia, int idSessao) const {
    const Usuario* u = user(idSessao);
    if (!u) return false;
    const PendenciaSLA* p = repositorio().findPendingSla(idPendencia);
    if (!p) return false;
    bool permitido = visaoTotal(u->role()) || (u->role() == Papel::EQUIPE_CAMPO && u->teamId() == p->teamId());
    if (!permitido) return false;
    pendencia = *p;
    return true;
}
