#include "regra_capacidade_equipe.h"

#include "constantes.h"
#include "repositorio.h"

// Construtor com os limites da prefeitura.
RegraCapacidadeEquipe::RegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia)
    : Regra<DadosOcorrencia>(), maxAtivas_(maxAtivas), maxPesadosDia_(maxPesadosDia) {}

// Destrutor.
RegraCapacidadeEquipe::~RegraCapacidadeEquipe() {}

// Recusa se a equipe estiver sem capacidade.
bool RegraCapacidadeEquipe::allows(const DadosOcorrencia& d) const {
    const Repositorio& repo = Repositorio::instance();
    if (repo.countActiveByTeam(d.teamId()) >= maxAtivas_) return false;  // limite de ativas
    if (d.weight() == Porte::PESADO &&
        repo.countHeavyByTeamAndDate(d.teamId(), d.date()) >= maxPesadosDia_)
        return false;  // limite de pesados no dia
    return true;
}

int RegraCapacidadeEquipe::maxActive() const { return maxAtivas_; }
int RegraCapacidadeEquipe::maxHeavyPerDay() const { return maxPesadosDia_; }
