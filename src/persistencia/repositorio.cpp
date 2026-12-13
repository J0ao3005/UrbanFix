#include "repositorio.h"

#include "constantes.h"
#include "conversor_registros.h"

// ------------------------------------------------------------------ corpo (RepositorioBody)

// Construtor padrão: ids começam em 100.
RepositorioBody::RepositorioBody()
    : proximoId_(100), dados_(0), usuarios_(), ocorrencias_(), execucoesOS_(), pendenciasSLA_(), alertas_() {}

// Destrutor: os vetores destroem as entidades (composição).
RepositorioBody::~RepositorioBody() {}

// ------------------------------------------------------------------ ciclo de vida

// Exclui tudo em cascata e reinicia os ids (no banco também, se houver um injetado).
void RepositorioBody::clear() {
    proximoId_ = 100;
    usuarios_.clear();
    ocorrencias_.clear();
    execucoesOS_.clear();
    pendenciasSLA_.clear();
    alertas_.clear();
    if (dados_) dados_->limparTudo();
}

int RepositorioBody::newId() { return proximoId_++; }

// ------------------------------------------------------------------ armazenamento (Sprint 10)

namespace {

/** Entradas: maior id visto até agora e um id. Saída: o maior dos dois. */
int maior(int atual, int id) { return id > atual ? id : atual; }

}  // namespace

// Injeção do acesso a dados: a memória passa a ser a cópia do banco e cada gravação
// seguinte também vai para o banco. O próximo id continua depois do maior id gravado.
bool RepositorioBody::setStorage(IAcessoDados* dados) {
    if (!dados) {
        dados_ = 0;
        return true;
    }
    if (!dados->pronto()) return false;

    usuarios_.clear();
    ocorrencias_.clear();
    execucoesOS_.clear();
    pendenciasSLA_.clear();
    alertas_.clear();
    int maiorId = 99;

    const std::vector<RegistroUsuario> us = dados->usuarios().listar();
    for (size_t i = 0; i < us.size(); ++i) {
        usuarios_.push_back(paraUsuario(us[i]));
        maiorId = maior(maiorId, us[i].id);
    }
    const std::vector<RegistroOcorrencia> oc = dados->ocorrencias().listar();
    for (size_t i = 0; i < oc.size(); ++i) {
        ocorrencias_.push_back(paraOcorrencia(oc[i]));
        maiorId = maior(maiorId, oc[i].id);
    }
    const std::vector<RegistroExecucao> ex = dados->execucoes().listar();
    for (size_t i = 0; i < ex.size(); ++i) execucoesOS_.push_back(paraExecucao(ex[i]));
    const std::vector<RegistroPendencia> pe = dados->pendencias().listar();
    for (size_t i = 0; i < pe.size(); ++i) {
        pendenciasSLA_.push_back(paraPendencia(pe[i]));
        maiorId = maior(maiorId, pe[i].id);
    }
    const std::vector<RegistroAlerta> al = dados->alertas().listar();
    for (size_t i = 0; i < al.size(); ++i) alertas_.push_back(paraAlerta(al[i]));

    proximoId_ = maiorId + 1;
    dados_ = dados;
    return true;
}

IAcessoDados* RepositorioBody::storage() const { return dados_; }

// ------------------------------------------------------------------ leitura

const std::vector<Usuario>& RepositorioBody::users() const { return usuarios_; }
const std::vector<Ocorrencia>& RepositorioBody::occurrences() const { return ocorrencias_; }
const std::vector<ExecucaoOS>& RepositorioBody::executions() const { return execucoesOS_; }
const std::vector<PendenciaSLA>& RepositorioBody::pendingSlas() const { return pendenciasSLA_; }
const std::vector<Alerta>& RepositorioBody::alerts() const { return alertas_; }

// ------------------------------------------------------------------ gravação

void RepositorioBody::addUser(const Usuario& usuario) {
    usuarios_.push_back(usuario);
    if (dados_) dados_->usuarios().inserir(paraRegistro(usuario));
}

void RepositorioBody::addOccurrence(const Ocorrencia& ocorrencia) {
    ocorrencias_.push_back(ocorrencia);
    if (dados_) dados_->ocorrencias().inserir(paraRegistro(ocorrencia));
}

// Substitui a ocorrência por uma cópia com a nova situação (Ocorrencia não tem setter).
bool RepositorioBody::updateOccurrenceStatus(int idOcorrencia, const std::string& situacao) {
    for (size_t i = 0; i < ocorrencias_.size(); ++i) {
        Ocorrencia& oc = ocorrencias_[i];
        if (oc.id() == idOcorrencia) {
            oc = Ocorrencia(oc.id(), oc.citizenId(), oc.details(), situacao);
            if (dados_) dados_->ocorrencias().atualizar(paraRegistro(oc));
            return true;
        }
    }
    return false;
}

void RepositorioBody::addExecution(const ExecucaoOS& execucao) {
    execucoesOS_.push_back(execucao);
    if (dados_) dados_->execucoes().inserir(paraRegistro(execucao));
}

void RepositorioBody::addPendingSla(const PendenciaSLA& pendencia) {
    pendenciasSLA_.push_back(pendencia);
    if (dados_) dados_->pendencias().inserir(paraRegistro(pendencia));
}

bool RepositorioBody::updatePendingSlaStatus(int idPendencia, const std::string& estado) {
    for (size_t i = 0; i < pendenciasSLA_.size(); ++i)
        if (pendenciasSLA_[i].id() == idPendencia) {
            pendenciasSLA_[i].setStatus(estado);
            if (dados_) dados_->pendencias().atualizar(paraRegistro(pendenciasSLA_[i]));
            return true;
        }
    return false;
}

// Não duplica o alerta do mesmo destinatário para a mesma pendência.
bool RepositorioBody::addAlert(const Alerta& alerta) {
    for (size_t i = 0; i < alertas_.size(); ++i)
        if (alertas_[i].recipientId() == alerta.recipientId() &&
            alertas_[i].pendingSlaId() == alerta.pendingSlaId())
            return false;
    alertas_.push_back(alerta);
    if (dados_) dados_->alertas().inserir(paraRegistro(alerta));
    return true;
}

// ------------------------------------------------------------------ contagens

// Conta as ocorrências ativas da equipe.
int RepositorioBody::countActiveByTeam(int idEquipe) const {
    int total = 0;
    for (size_t i = 0; i < ocorrencias_.size(); ++i)
        if (ocorrencias_[i].teamId() == idEquipe &&
            ocorrencias_[i].status() == SituacaoOcorrencia::CONFIRMADA)
            ++total;
    return total;
}

// Conta os serviços pesados da equipe na data.
int RepositorioBody::countHeavyByTeamAndDate(int idEquipe, const Data& data) const {
    int total = 0;
    for (size_t i = 0; i < ocorrencias_.size(); ++i) {
        const Ocorrencia& oc = ocorrencias_[i];
        if (oc.teamId() == idEquipe && oc.weight() == Porte::PESADO && oc.details().date() == data)
            ++total;
    }
    return total;
}

// ------------------------------------------------------------------ buscas

const Usuario* RepositorioBody::findUser(int id) const {
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].id() == id) return &usuarios_[i];
    return 0;
}

const Ocorrencia* RepositorioBody::findOccurrence(int id) const {
    for (size_t i = 0; i < ocorrencias_.size(); ++i)
        if (ocorrencias_[i].id() == id) return &ocorrencias_[i];
    return 0;
}

const PendenciaSLA* RepositorioBody::findPendingSla(int id) const {
    for (size_t i = 0; i < pendenciasSLA_.size(); ++i)
        if (pendenciasSLA_[i].id() == id) return &pendenciasSLA_[i];
    return 0;
}

const ExecucaoOS* RepositorioBody::findExecution(int idOcorrencia) const {
    for (size_t i = 0; i < execucoesOS_.size(); ++i)
        if (execucoesOS_[i].occurrenceId() == idOcorrencia) return &execucoesOS_[i];
    return 0;
}

bool RepositorioBody::teamExists(int idEquipe) const {
    if (idEquipe <= 0) return false;
    for (size_t i = 0; i < usuarios_.size(); ++i)
        if (usuarios_[i].role() == Papel::EQUIPE_CAMPO && usuarios_[i].teamId() == idEquipe) return true;
    return false;
}

bool RepositorioBody::hasActiveService(const std::string& local, const std::string& categoria) const {
    for (size_t i = 0; i < ocorrencias_.size(); ++i) {
        const Ocorrencia& oc = ocorrencias_[i];
        if (oc.status() == SituacaoOcorrencia::CONFIRMADA && oc.details().place() == local &&
            oc.details().category() == categoria)
            return true;
    }
    return false;
}

bool RepositorioBody::hasOpenPending(int idOcorrencia) const {
    for (size_t i = 0; i < pendenciasSLA_.size(); ++i)
        if (pendenciasSLA_[i].occurrenceId() == idOcorrencia &&
            pendenciasSLA_[i].status() == SituacaoPendencia::ABERTA)
            return true;
    return false;
}

// ------------------------------------------------------------------ handle (Repositorio)

// Construtor privado (singleton): o Handle<RepositorioBody> cria o corpo com o repositório vazio.
Repositorio::Repositorio() : IRepositorio(), Handle<RepositorioBody>() {}

// Destrutor privado: o Handle<RepositorioBody> solta a referência e o corpo destrói os dados.
Repositorio::~Repositorio() {}

// Instância única, criada no primeiro uso.
Repositorio& Repositorio::instance() {
    static Repositorio unico;
    return unico;
}

// Função global da interface: devolve o singleton visto como IRepositorio.
IRepositorio& repositorio() { return Repositorio::instance(); }

// Todas as operações abaixo apenas delegam ao corpo.

void Repositorio::clear() { pImpl_->clear(); }
int Repositorio::newId() { return pImpl_->newId(); }
bool Repositorio::setStorage(IAcessoDados* dados) { return pImpl_->setStorage(dados); }
IAcessoDados* Repositorio::storage() const { return pImpl_->storage(); }

const std::vector<Usuario>& Repositorio::users() const { return pImpl_->users(); }
const std::vector<Ocorrencia>& Repositorio::occurrences() const { return pImpl_->occurrences(); }
const std::vector<ExecucaoOS>& Repositorio::executions() const { return pImpl_->executions(); }
const std::vector<PendenciaSLA>& Repositorio::pendingSlas() const { return pImpl_->pendingSlas(); }
const std::vector<Alerta>& Repositorio::alerts() const { return pImpl_->alerts(); }

void Repositorio::addUser(const Usuario& usuario) { pImpl_->addUser(usuario); }
void Repositorio::addOccurrence(const Ocorrencia& ocorrencia) { pImpl_->addOccurrence(ocorrencia); }
bool Repositorio::updateOccurrenceStatus(int idOcorrencia, const std::string& situacao) {
    return pImpl_->updateOccurrenceStatus(idOcorrencia, situacao);
}
void Repositorio::addExecution(const ExecucaoOS& execucao) { pImpl_->addExecution(execucao); }
void Repositorio::addPendingSla(const PendenciaSLA& pendencia) { pImpl_->addPendingSla(pendencia); }
bool Repositorio::updatePendingSlaStatus(int idPendencia, const std::string& estado) {
    return pImpl_->updatePendingSlaStatus(idPendencia, estado);
}
bool Repositorio::addAlert(const Alerta& alerta) { return pImpl_->addAlert(alerta); }

int Repositorio::countActiveByTeam(int idEquipe) const { return pImpl_->countActiveByTeam(idEquipe); }
int Repositorio::countHeavyByTeamAndDate(int idEquipe, const Data& data) const {
    return pImpl_->countHeavyByTeamAndDate(idEquipe, data);
}

const Usuario* Repositorio::findUser(int id) const { return pImpl_->findUser(id); }
const Ocorrencia* Repositorio::findOccurrence(int id) const { return pImpl_->findOccurrence(id); }
const PendenciaSLA* Repositorio::findPendingSla(int id) const { return pImpl_->findPendingSla(id); }
const ExecucaoOS* Repositorio::findExecution(int idOcorrencia) const {
    return pImpl_->findExecution(idOcorrencia);
}
bool Repositorio::teamExists(int idEquipe) const { return pImpl_->teamExists(idEquipe); }
bool Repositorio::hasActiveService(const std::string& local, const std::string& categoria) const {
    return pImpl_->hasActiveService(local, categoria);
}
bool Repositorio::hasOpenPending(int idOcorrencia) const { return pImpl_->hasOpenPending(idOcorrencia); }
