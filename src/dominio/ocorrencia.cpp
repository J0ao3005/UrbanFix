#include "ocorrencia.h"

// ------------------------------------------------------------------ corpo (OcorrenciaBody)

// Construtor padrão: ocorrência vazia.
OcorrenciaBody::OcorrenciaBody() : id_(0), idCidadao_(0), idEquipe_(0), dados_(), situacao_() {}

// Construtor com valores; a equipe é copiada dos dados.
OcorrenciaBody::OcorrenciaBody(int id, int idCidadao, const DadosOcorrencia& dados,
                               const std::string& situacao)
    : id_(id), idCidadao_(idCidadao), idEquipe_(dados.teamId()), dados_(dados), situacao_(situacao) {}

// Destrutor: DadosOcorrencia é destruído automaticamente (composição).
OcorrenciaBody::~OcorrenciaBody() {}

int OcorrenciaBody::id() const { return id_; }
int OcorrenciaBody::citizenId() const { return idCidadao_; }
int OcorrenciaBody::teamId() const { return idEquipe_; }
const DadosOcorrencia& OcorrenciaBody::details() const { return dados_; }
std::string OcorrenciaBody::weight() const { return dados_.weight(); }
std::string OcorrenciaBody::status() const { return situacao_; }

// ------------------------------------------------------------------ handle (Ocorrencia)

// Construtor padrão: o Handle<OcorrenciaBody> cria o corpo padrão (ocorrência vazia).
Ocorrencia::Ocorrencia() : Handle<OcorrenciaBody>() {}

// Construtor com valores: troca o corpo padrão pelo corpo com os valores.
Ocorrencia::Ocorrencia(int id, int idCidadao, const DadosOcorrencia& dados,
                       const std::string& situacao)
    : Handle<OcorrenciaBody>() {
    trocarCorpo(pImpl_, new OcorrenciaBody(id, idCidadao, dados, situacao));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
Ocorrencia::Ocorrencia(const Ocorrencia& outra) : Handle<OcorrenciaBody>(outra) {}

// Atribuição: o Handle<OcorrenciaBody> cuida da contagem de referências e da auto-atribuição.
Ocorrencia& Ocorrencia::operator=(const Ocorrencia& outra) {
    Handle<OcorrenciaBody>::operator=(outra);
    return *this;
}

// Destrutor: o Handle<OcorrenciaBody> solta a referência.
Ocorrencia::~Ocorrencia() {}

int Ocorrencia::id() const { return pImpl_->id(); }
int Ocorrencia::citizenId() const { return pImpl_->citizenId(); }
int Ocorrencia::teamId() const { return pImpl_->teamId(); }
const DadosOcorrencia& Ocorrencia::details() const { return pImpl_->details(); }
std::string Ocorrencia::weight() const { return pImpl_->weight(); }
std::string Ocorrencia::status() const { return pImpl_->status(); }
