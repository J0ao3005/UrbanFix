#include "ocorrencia.h"

// Construtor padrão: ocorrência vazia.
Ocorrencia::Ocorrencia() : id_(0), idCidadao_(0), idEquipe_(0), dados_(), situacao_() {}

// Construtor com valores; a equipe é copiada dos dados.
Ocorrencia::Ocorrencia(int id, int idCidadao, const DadosOcorrencia& dados,
                       const std::string& situacao)
    : id_(id), idCidadao_(idCidadao), idEquipe_(dados.teamId()), dados_(dados), situacao_(situacao) {}

// Construtor de cópia (profunda).
Ocorrencia::Ocorrencia(const Ocorrencia& outra)
    : id_(outra.id_), idCidadao_(outra.idCidadao_), idEquipe_(outra.idEquipe_),
      dados_(outra.dados_), situacao_(outra.situacao_) {}

// Atribuição com proteção contra auto-atribuição.
Ocorrencia& Ocorrencia::operator=(const Ocorrencia& outra) {
    if (this != &outra) {
        id_ = outra.id_;
        idCidadao_ = outra.idCidadao_;
        idEquipe_ = outra.idEquipe_;
        dados_ = outra.dados_;
        situacao_ = outra.situacao_;
    }
    return *this;
}

// Destrutor: DadosOcorrencia é destruído automaticamente (composição).
Ocorrencia::~Ocorrencia() {}

int Ocorrencia::id() const { return id_; }
int Ocorrencia::citizenId() const { return idCidadao_; }
int Ocorrencia::teamId() const { return idEquipe_; }
const DadosOcorrencia& Ocorrencia::details() const { return dados_; }
std::string Ocorrencia::weight() const { return dados_.weight(); }
std::string Ocorrencia::status() const { return situacao_; }
