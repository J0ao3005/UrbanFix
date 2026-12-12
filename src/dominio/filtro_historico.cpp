#include "filtro_historico.h"

// ------------------------------------------------------------------ corpo (FiltroHistoricoBody)

// Construtor (padrão quando chamado sem argumentos).
FiltroHistoricoBody::FiltroHistoricoBody(const Data& inicio, const Data& fim, int idCidadao,
                                         int idEquipe)
    : inicio_(inicio), fim_(fim), idCidadao_(idCidadao), idEquipe_(idEquipe) {}

// Destrutor: nada a liberar.
FiltroHistoricoBody::~FiltroHistoricoBody() {}

Data FiltroHistoricoBody::start() const { return inicio_; }
Data FiltroHistoricoBody::end() const { return fim_; }
int FiltroHistoricoBody::citizenId() const { return idCidadao_; }
int FiltroHistoricoBody::teamId() const { return idEquipe_; }

// ------------------------------------------------------------------ handle (FiltroHistorico)

// Construtor (padrão quando chamado sem argumentos): troca o corpo padrão pelo corpo com os valores.
FiltroHistorico::FiltroHistorico(const Data& inicio, const Data& fim, int idCidadao, int idEquipe)
    : Handle<FiltroHistoricoBody>() {
    trocarCorpo(pImpl_, new FiltroHistoricoBody(inicio, fim, idCidadao, idEquipe));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
FiltroHistorico::FiltroHistorico(const FiltroHistorico& outro)
    : Handle<FiltroHistoricoBody>(outro) {}

// Atribuição: o Handle<FiltroHistoricoBody> cuida da contagem de referências e da auto-atribuição.
FiltroHistorico& FiltroHistorico::operator=(const FiltroHistorico& outro) {
    Handle<FiltroHistoricoBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<FiltroHistoricoBody> solta a referência.
FiltroHistorico::~FiltroHistorico() {}

Data FiltroHistorico::start() const { return pImpl_->start(); }
Data FiltroHistorico::end() const { return pImpl_->end(); }
int FiltroHistorico::citizenId() const { return pImpl_->citizenId(); }
int FiltroHistorico::teamId() const { return pImpl_->teamId(); }
