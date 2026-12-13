#include "sistema_equipe.h"

#include "i_repositorio.h"
#include "sistema_composto.h"

SistemaEquipe::SistemaEquipe(const std::string& nome, int idEquipe) {
    trocarCorpo(pImpl_, new SistemaEquipeBody(nome, idEquipe));
}

SistemaEquipe::~SistemaEquipe() {
    if (pImpl_->pai_) pImpl_->pai_->remove(*this);
}

std::string SistemaEquipe::getName() const { return pImpl_->nome_; }

int SistemaEquipe::getValue() const { return repositorio().countActiveByTeam(pImpl_->idEquipe_); }

bool SistemaEquipe::contem(const Sistema& outro) const { return &outro == this; }

SistemaCompostoBody* SistemaEquipe::pai() const { return pImpl_->pai_; }

void SistemaEquipe::definirPai(SistemaCompostoBody* pai) { pImpl_->pai_ = pai; }
