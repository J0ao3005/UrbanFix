#include "pendencia_sla.h"

// ------------------------------------------------------------------ corpo (PendenciaSLABody)

// Construtor (padrão quando chamado sem argumentos).
PendenciaSLABody::PendenciaSLABody(int id, int idOcorrencia, int idEquipe, const std::string& estado)
    : id_(id), idOcorrencia_(idOcorrencia), idEquipe_(idEquipe), estado_(estado) {}

// Construtor de cópia: copia os campos; o contador de referências recomeça em zero.
PendenciaSLABody::PendenciaSLABody(const PendenciaSLABody& outro)
    : Body(), id_(outro.id_), idOcorrencia_(outro.idOcorrencia_), idEquipe_(outro.idEquipe_),
      estado_(outro.estado_) {}

// Destrutor: nada a liberar.
PendenciaSLABody::~PendenciaSLABody() {}

int PendenciaSLABody::id() const { return id_; }
int PendenciaSLABody::occurrenceId() const { return idOcorrencia_; }
int PendenciaSLABody::teamId() const { return idEquipe_; }
std::string PendenciaSLABody::status() const { return estado_; }

void PendenciaSLABody::setStatus(const std::string& estado) { estado_ = estado; }

// ------------------------------------------------------------------ handle (PendenciaSLA)

// Construtor (padrão quando chamado sem argumentos): troca o corpo padrão pelo corpo com os valores.
PendenciaSLA::PendenciaSLA(int id, int idOcorrencia, int idEquipe, const std::string& estado)
    : Handle<PendenciaSLABody>() {
    trocarCorpo(pImpl_, new PendenciaSLABody(id, idOcorrencia, idEquipe, estado));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
PendenciaSLA::PendenciaSLA(const PendenciaSLA& outra) : Handle<PendenciaSLABody>(outra) {}

// Atribuição: o Handle<PendenciaSLABody> cuida da contagem de referências e da auto-atribuição.
PendenciaSLA& PendenciaSLA::operator=(const PendenciaSLA& outra) {
    Handle<PendenciaSLABody>::operator=(outra);
    return *this;
}

// Destrutor: o Handle<PendenciaSLABody> solta a referência.
PendenciaSLA::~PendenciaSLA() {}

int PendenciaSLA::id() const { return pImpl_->id(); }
int PendenciaSLA::occurrenceId() const { return pImpl_->occurrenceId(); }
int PendenciaSLA::teamId() const { return pImpl_->teamId(); }
std::string PendenciaSLA::status() const { return pImpl_->status(); }

// Altera a pendência: copy-on-write, para não mudar as outras cópias que dividem o corpo.
void PendenciaSLA::setStatus(const std::string& estado) {
    separarCorpo(pImpl_);
    pImpl_->setStatus(estado);
}
