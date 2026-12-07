#include "filtro_historico.h"

// Construtor (padrão quando chamado sem argumentos).
FiltroHistorico::FiltroHistorico(const Data& inicio, const Data& fim, int idCidadao, int idEquipe)
    : inicio_(inicio), fim_(fim), idCidadao_(idCidadao), idEquipe_(idEquipe) {}

// Construtor de cópia (profunda).
FiltroHistorico::FiltroHistorico(const FiltroHistorico& outro)
    : inicio_(outro.inicio_), fim_(outro.fim_), idCidadao_(outro.idCidadao_),
      idEquipe_(outro.idEquipe_) {}

// Atribuição com proteção contra auto-atribuição.
FiltroHistorico& FiltroHistorico::operator=(const FiltroHistorico& outro) {
    if (this != &outro) {
        inicio_ = outro.inicio_;
        fim_ = outro.fim_;
        idCidadao_ = outro.idCidadao_;
        idEquipe_ = outro.idEquipe_;
    }
    return *this;
}

// Destrutor: nada a liberar.
FiltroHistorico::~FiltroHistorico() {}

Data FiltroHistorico::start() const { return inicio_; }
Data FiltroHistorico::end() const { return fim_; }
int FiltroHistorico::citizenId() const { return idCidadao_; }
int FiltroHistorico::teamId() const { return idEquipe_; }
