#include "alerta.h"

// Construtor (padrão quando chamado sem argumentos).
Alerta::Alerta(int idDestinatario, int idPendenciaSLA)
    : idDest_(idDestinatario), idPendSLA_(idPendenciaSLA) {}

// Construtor de cópia (profunda).
Alerta::Alerta(const Alerta& outro) : idDest_(outro.idDest_), idPendSLA_(outro.idPendSLA_) {}

// Atribuição com proteção contra auto-atribuição.
Alerta& Alerta::operator=(const Alerta& outro) {
    if (this != &outro) {
        idDest_ = outro.idDest_;
        idPendSLA_ = outro.idPendSLA_;
    }
    return *this;
}

// Destrutor: nada a liberar.
Alerta::~Alerta() {}

int Alerta::recipientId() const { return idDest_; }
int Alerta::pendingSlaId() const { return idPendSLA_; }
