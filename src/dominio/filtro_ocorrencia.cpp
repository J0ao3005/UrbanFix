#include "filtro_ocorrencia.h"

// Construtor (padrão quando chamado sem argumentos).
FiltroOcorrencia::FiltroOcorrencia(const Data& inicio, const Data& fim,
                                   const std::string& situacao, int idEquipe)
    : inicio_(inicio), fim_(fim), situacao_(situacao), idEquipe_(idEquipe) {}

// Construtor de cópia (profunda).
FiltroOcorrencia::FiltroOcorrencia(const FiltroOcorrencia& outro)
    : inicio_(outro.inicio_), fim_(outro.fim_), situacao_(outro.situacao_),
      idEquipe_(outro.idEquipe_) {}

// Atribuição com proteção contra auto-atribuição.
FiltroOcorrencia& FiltroOcorrencia::operator=(const FiltroOcorrencia& outro) {
    if (this != &outro) {
        inicio_ = outro.inicio_;
        fim_ = outro.fim_;
        situacao_ = outro.situacao_;
        idEquipe_ = outro.idEquipe_;
    }
    return *this;
}

// Destrutor: nada a liberar.
FiltroOcorrencia::~FiltroOcorrencia() {}

Data FiltroOcorrencia::start() const { return inicio_; }
Data FiltroOcorrencia::end() const { return fim_; }
std::string FiltroOcorrencia::status() const { return situacao_; }
int FiltroOcorrencia::teamId() const { return idEquipe_; }
