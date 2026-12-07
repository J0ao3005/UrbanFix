#include "repositorio.h"

#include "constantes.h"

// Construtor privado: ids começam em 100.
Repositorio::Repositorio()
    : IRepositorio(), proximoId_(100), usuarios_(), ocorrencias_(), execucoesOS_(), pendenciasSLA_(),
      alertas_() {}

// Destrutor privado: os vetores destroem as entidades (composição).
Repositorio::~Repositorio() {}

// Instância única, criada no primeiro uso.
Repositorio& Repositorio::instance() {
    static Repositorio unico;
    return unico;
}

// Função global da interface: devolve o singleton visto como IRepositorio.
IRepositorio& repositorio() { return Repositorio::instance(); }

// ------------------------------------------------------------------ ciclo de vida

// Exclui tudo em cascata e reinicia os ids.
void Repositorio::clear() {
    proximoId_ = 100;
    usuarios_.clear();
    ocorrencias_.clear();
    execucoesOS_.clear();
    pendenciasSLA_.clear();
    alertas_.clear();
}

int Repositorio::newId() { return proximoId_++; }

// ------------------------------------------------------------------ leitura

const std::vector<Usuario>& Repositorio::users() const { return usuarios_; }
const std::vector<Ocorrencia>& Repositorio::occurrences() const { return ocorrencias_; }
const std::vector<ExecucaoOS>& Repositorio::executions() const { return execucoesOS_; }
const std::vector<PendenciaSLA>& Repositorio::pendingSlas() const { return pendenciasSLA_; }
const std::vector<Alerta>& Repositorio::alerts() const { return alertas_; }

// ------------------------------------------------------------------ gravação

void Repositorio::addUser(const Usuario& usuario) { usuarios_.push_back(usuario); }

void Repositorio::addOccurrence(const Ocorrencia& ocorrencia) { ocorrencias_.push_back(ocorrencia); }

// Substitui a ocorrência por uma cópia com a nova situação (Ocorrencia não tem setter).
bool Repositorio::updateOccurrenceStatus(int idOcorrencia, const std::string& situacao) {
    for (size_t i = 0; i < ocorrencias_.size(); ++i) {
        Ocorrencia& oc = ocorrencias_[i];
        if (oc.id() == idOcorrencia) {
            oc = Ocorrencia(oc.id(), oc.citizenId(), oc.details(), situacao);
            return true;
        }
    }
    return false;
}

void Repositorio::addExecution(const ExecucaoOS& execucao) { execucoesOS_.push_back(execucao); }

void Repositorio::addPendingSla(const PendenciaSLA& pendencia) { pendenciasSLA_.push_back(pendencia); }

bool Repositorio::updatePendingSlaStatus(int idPendencia, const std::string& estado) {
    for (size_t i = 0; i < pendenciasSLA_.size(); ++i)
        if (pendenciasSLA_[i].id() == idPendencia) {
            pendenciasSLA_[i].setStatus(estado);
            return true;
        }
    return false;
}

// Não duplica o alerta do mesmo destinatário para a mesma pendência.
bool Repositorio::addAlert(const Alerta& alerta) {
    for (size_t i = 0; i < alertas_.size(); ++i)
        if (alertas_[i].recipientId() == alerta.recipientId() &&
            alertas_[i].pendingSlaId() == alerta.pendingSlaId())
            return false;
    alertas_.push_back(alerta);
    return true;
}

// ------------------------------------------------------------------ contagens

// Conta as ocorrências ativas da equipe.
int Repositorio::countActiveByTeam(int idEquipe) const {
    int total = 0;
    for (size_t i = 0; i < ocorrencias_.size(); ++i)
        if (ocorrencias_[i].teamId() == idEquipe &&
            ocorrencias_[i].status() == SituacaoOcorrencia::CONFIRMADA)
            ++total;
    return total;
}

// Conta os serviços pesados da equipe na data.
int Repositorio::countHeavyByTeamAndDate(int idEquipe, const Data& data) const {
    int total = 0;
    for (size_t i = 0; i < ocorrencias_.size(); ++i) {
        const Ocorrencia& oc = ocorrencias_[i];
        if (oc.teamId() == idEquipe && oc.weight() == Porte::PESADO && oc.details().date() == data)
            ++total;
    }
    return total;
}

// ------------------------------------------------------------------ buscas

const Usuario* Repositorio::findUser(int id) const {
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].id() == id) return &usuarios_[i];
    return 0;
}

const Ocorrencia* Repositorio::findOccurrence(int id) const {
    for (size_t i = 0; i < ocorrencias_.size(); ++i)
        if (ocorrencias_[i].id() == id) return &ocorrencias_[i];
    return 0;
}

const PendenciaSLA* Repositorio::findPendingSla(int id) const {
    for (size_t i = 0; i < pendenciasSLA_.size(); ++i)
        if (pendenciasSLA_[i].id() == id) return &pendenciasSLA_[i];
    return 0;
}

const ExecucaoOS* Repositorio::findExecution(int idOcorrencia) const {
    for (size_t i = 0; i < execucoesOS_.size(); ++i)
        if (execucoesOS_[i].occurrenceId() == idOcorrencia) return &execucoesOS_[i];
    return 0;
}

bool Repositorio::teamExists(int idEquipe) const {
    if (idEquipe <= 0) return false;
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].role() == Papel::EQUIPE_CAMPO && usuarios_[i].teamId() == idEquipe) return true;
    return false;
}

bool Repositorio::hasActiveService(const std::string& local, const std::string& categoria) const {
    for (size_t i = 0; i < ocorrencias_.size(); ++i) {
        const Ocorrencia& oc = ocorrencias_[i];
        if (oc.status() == SituacaoOcorrencia::CONFIRMADA && oc.details().place() == local &&
            oc.details().category() == categoria)
            return true;
    }
    return false;
}

bool Repositorio::hasOpenPending(int idOcorrencia) const {
    for (size_t i = 0; i < pendenciasSLA_.size(); ++i)
        if (pendenciasSLA_[i].occurrenceId() == idOcorrencia &&
            pendenciasSLA_[i].status() == SituacaoPendencia::ABERTA)
            return true;
    return false;
}
