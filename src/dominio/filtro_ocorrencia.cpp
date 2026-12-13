#include "filtro_ocorrencia.h"

// ------------------------------------------------------------------ corpo (FiltroOcorrenciaBody)

// Construtor (padrão quando chamado sem argumentos).
FiltroOcorrenciaBody::FiltroOcorrenciaBody(const Data& inicio, const Data& fim,
                                           const std::string& situacao, int idEquipe)
    : inicio_(inicio), fim_(fim), situacao_(situacao), idEquipe_(idEquipe) {}

// Destrutor: nada a liberar.
FiltroOcorrenciaBody::~FiltroOcorrenciaBody() {}

Data FiltroOcorrenciaBody::start() const { return inicio_; }
Data FiltroOcorrenciaBody::end() const { return fim_; }
std::string FiltroOcorrenciaBody::status() const { return situacao_; }
int FiltroOcorrenciaBody::teamId() const { return idEquipe_; }

// ------------------------------------------------------------------ handle (FiltroOcorrencia)

// Construtor (padrão quando chamado sem argumentos): troca o corpo padrão pelo corpo com os valores.
FiltroOcorrencia::FiltroOcorrencia(const Data& inicio, const Data& fim,
                                   const std::string& situacao, int idEquipe)
    : Handle<FiltroOcorrenciaBody>() {
    trocarCorpo(pImpl_, new FiltroOcorrenciaBody(inicio, fim, situacao, idEquipe));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
FiltroOcorrencia::FiltroOcorrencia(const FiltroOcorrencia& outro)
    : Handle<FiltroOcorrenciaBody>(outro) {}

// Atribuição: o Handle<FiltroOcorrenciaBody> cuida da contagem de referências e da auto-atribuição.
FiltroOcorrencia& FiltroOcorrencia::operator=(const FiltroOcorrencia& outro) {
    Handle<FiltroOcorrenciaBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<FiltroOcorrenciaBody> solta a referência.
FiltroOcorrencia::~FiltroOcorrencia() {}

Data FiltroOcorrencia::start() const { return pImpl_->start(); }
Data FiltroOcorrencia::end() const { return pImpl_->end(); }
std::string FiltroOcorrencia::status() const { return pImpl_->status(); }
int FiltroOcorrencia::teamId() const { return pImpl_->teamId(); }
