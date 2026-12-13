#include "alerta.h"

// ------------------------------------------------------------------ corpo (AlertaBody)

// Construtor (padrão quando chamado sem argumentos).
AlertaBody::AlertaBody(int idDestinatario, int idPendenciaSLA)
    : idDest_(idDestinatario), idPendSLA_(idPendenciaSLA) {}

// Destrutor: nada a liberar.
AlertaBody::~AlertaBody() {}

int AlertaBody::recipientId() const { return idDest_; }
int AlertaBody::pendingSlaId() const { return idPendSLA_; }

// ------------------------------------------------------------------ handle (Alerta)

// Construtor (padrão quando chamado sem argumentos): troca o corpo padrão pelo corpo com os valores.
Alerta::Alerta(int idDestinatario, int idPendenciaSLA) : Handle<AlertaBody>() {
    trocarCorpo(pImpl_, new AlertaBody(idDestinatario, idPendenciaSLA));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
Alerta::Alerta(const Alerta& outro) : Handle<AlertaBody>(outro) {}

// Atribuição: o Handle<AlertaBody> cuida da contagem de referências e da auto-atribuição.
Alerta& Alerta::operator=(const Alerta& outro) {
    Handle<AlertaBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<AlertaBody> solta a referência.
Alerta::~Alerta() {}

int Alerta::recipientId() const { return pImpl_->recipientId(); }
int Alerta::pendingSlaId() const { return pImpl_->pendingSlaId(); }
