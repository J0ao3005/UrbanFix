#include "regra_capacidade_equipe.h"

#include "constantes.h"
#include "i_repositorio.h"

// ------------------------------------------------------------------ corpo (RegraCapacidadeEquipeBody)

// Construtor com os limites da prefeitura (padrão: 5 ativas e 1 pesado por dia).
RegraCapacidadeEquipeBody::RegraCapacidadeEquipeBody(int maxAtivas, int maxPesadosDia)
    : maxAtivas_(maxAtivas), maxPesadosDia_(maxPesadosDia) {}

// Destrutor.
RegraCapacidadeEquipeBody::~RegraCapacidadeEquipeBody() {}

// Recusa se a equipe estiver sem capacidade.
bool RegraCapacidadeEquipeBody::allows(const DadosOcorrencia& d) const {
    const IRepositorio& repo = repositorio();
    if (repo.countActiveByTeam(d.teamId()) >= maxAtivas_) return false;  // limite de ativas
    if (d.weight() == Porte::PESADO &&
        repo.countHeavyByTeamAndDate(d.teamId(), d.date()) >= maxPesadosDia_)
        return false;  // limite de pesados no dia
    return true;
}

int RegraCapacidadeEquipeBody::maxActive() const { return maxAtivas_; }
int RegraCapacidadeEquipeBody::maxHeavyPerDay() const { return maxPesadosDia_; }

// ------------------------------------------------------------------ handle (RegraCapacidadeEquipe)

// Construtor com os limites da prefeitura: troca o corpo padrão pelo corpo com os limites.
RegraCapacidadeEquipe::RegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia)
    : Regra<DadosOcorrencia>(), Handle<RegraCapacidadeEquipeBody>() {
    trocarCorpo(pImpl_, new RegraCapacidadeEquipeBody(maxAtivas, maxPesadosDia));
}

// Destrutor: o Handle<RegraCapacidadeEquipeBody> solta a referência.
RegraCapacidadeEquipe::~RegraCapacidadeEquipe() {}

bool RegraCapacidadeEquipe::allows(const DadosOcorrencia& d) const { return pImpl_->allows(d); }

int RegraCapacidadeEquipe::maxActive() const { return pImpl_->maxActive(); }
int RegraCapacidadeEquipe::maxHeavyPerDay() const { return pImpl_->maxHeavyPerDay(); }
