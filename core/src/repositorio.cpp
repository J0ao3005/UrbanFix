#include "repositorio.h"

#include "constantes.h"

// Construtor privado: ids começam em 100.
Repositorio::Repositorio() : proximoId_(100) {}

// Destrutor privado: os vetores destroem as entidades (composição).
Repositorio::~Repositorio() {}

// Instância única, criada no primeiro uso.
Repositorio& Repositorio::instance() {
    static Repositorio unico;
    return unico;
}

// Exclui tudo em cascata e reinicia os ids.
void Repositorio::clear() {
    proximoId_ = 100;
    usuarios.clear();
    ocorrencias.clear();
    execucoesOS.clear();
    pendenciasSLA.clear();
    alertas.clear();
}

int Repositorio::newId() { return proximoId_++; }

// Conta as ocorrências ativas da equipe.
int Repositorio::countActiveByTeam(int idEq) const {
    int total = 0;
    for (size_t i = 0; i < ocorrencias.size(); ++i)
        if (ocorrencias[i].teamId() == idEq && ocorrencias[i].status() == SituacaoOcorrencia::CONFIRMADA)
            ++total;
    return total;
}

// Conta os serviços pesados da equipe na data.
int Repositorio::countHeavyByTeamAndDate(int idEq, const Data& d) const {
    int total = 0;
    for (size_t i = 0; i < ocorrencias.size(); ++i) {
        const Ocorrencia& oc = ocorrencias[i];
        if (oc.teamId() == idEq && oc.weight() == Porte::PESADO && oc.details().date() == d) ++total;
    }
    return total;
}

const Usuario* Repositorio::findUser(int id) const {
    for (size_t i = 0; i < usuarios.size(); ++i)
        if (usuarios[i].id() == id) return &usuarios[i];
    return 0;
}

const Ocorrencia* Repositorio::findOccurrence(int id) const {
    for (size_t i = 0; i < ocorrencias.size(); ++i)
        if (ocorrencias[i].id() == id) return &ocorrencias[i];
    return 0;
}

const PendenciaSLA* Repositorio::findPendingSla(int id) const {
    for (size_t i = 0; i < pendenciasSLA.size(); ++i)
        if (pendenciasSLA[i].id() == id) return &pendenciasSLA[i];
    return 0;
}

const ExecucaoOS* Repositorio::findExecution(int idOcorrencia) const {
    for (size_t i = 0; i < execucoesOS.size(); ++i)
        if (execucoesOS[i].occurrenceId() == idOcorrencia) return &execucoesOS[i];
    return 0;
}

bool Repositorio::teamExists(int idEq) const {
    if (idEq <= 0) return false;
    for (size_t i = 0; i < usuarios.size(); ++i)
        if (usuarios[i].role() == Papel::EQUIPE_CAMPO && usuarios[i].teamId() == idEq) return true;
    return false;
}

bool Repositorio::hasActiveService(const std::string& local, const std::string& categoria) const {
    for (size_t i = 0; i < ocorrencias.size(); ++i) {
        const Ocorrencia& oc = ocorrencias[i];
        if (oc.status() == SituacaoOcorrencia::CONFIRMADA && oc.details().place() == local &&
            oc.details().category() == categoria)
            return true;
    }
    return false;
}

bool Repositorio::hasOpenPending(int idOcorrencia) const {
    for (size_t i = 0; i < pendenciasSLA.size(); ++i)
        if (pendenciasSLA[i].occurrenceId() == idOcorrencia &&
            pendenciasSLA[i].status() == SituacaoPendencia::ABERTA)
            return true;
    return false;
}
