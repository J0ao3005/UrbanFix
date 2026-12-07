#include "pendencia_sla.h"

// Construtor (padrão quando chamado sem argumentos).
PendenciaSLA::PendenciaSLA(int id, int idOcorrencia, int idEquipe, const std::string& estado)
    : id_(id), idOcorrencia_(idOcorrencia), idEquipe_(idEquipe), estado_(estado) {}

// Construtor de cópia (profunda).
PendenciaSLA::PendenciaSLA(const PendenciaSLA& outra)
    : id_(outra.id_), idOcorrencia_(outra.idOcorrencia_), idEquipe_(outra.idEquipe_),
      estado_(outra.estado_) {}

// Atribuição com proteção contra auto-atribuição.
PendenciaSLA& PendenciaSLA::operator=(const PendenciaSLA& outra) {
    if (this != &outra) {
        id_ = outra.id_;
        idOcorrencia_ = outra.idOcorrencia_;
        idEquipe_ = outra.idEquipe_;
        estado_ = outra.estado_;
    }
    return *this;
}

// Destrutor: nada a liberar.
PendenciaSLA::~PendenciaSLA() {}

int PendenciaSLA::id() const { return id_; }
int PendenciaSLA::occurrenceId() const { return idOcorrencia_; }
int PendenciaSLA::teamId() const { return idEquipe_; }
std::string PendenciaSLA::status() const { return estado_; }

void PendenciaSLA::setStatus(const std::string& estado) { estado_ = estado; }
