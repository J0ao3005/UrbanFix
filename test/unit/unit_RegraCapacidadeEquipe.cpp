#undef NDEBUG
#include <cassert>

#include "unit_RegraCapacidadeEquipe.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/i_repositorio.h"
#include "../../src/regra_capacidade_equipe.h"

namespace {
/** Grava direto no Repositorio uma ocorrência Confirmada da equipe 2. Entradas: endereço, data e porte. */
void ativa(const std::string& local, const Data& data, const std::string& porte) {
    IRepositorio& r = repositorio();
    r.addOccurrence(Ocorrencia(r.newId(), 7, dadosOcorrencia(local, data, porte, 2), SituacaoOcorrencia::CONFIRMADA));
}
}  // namespace

void unit_RegraCapacidadeEquipe_constructor(void) {
    RegraCapacidadeEquipe padrao;
    assert(padrao.maxActive() == 5 && padrao.maxHeavyPerDay() == 1);  // valores da seção 3.2
    RegraCapacidadeEquipe outra(3, 2);
    assert(outra.maxActive() == 3 && outra.maxHeavyPerDay() == 2);
}

void unit_RegraCapacidadeEquipe_destructor(void) {
    Regra<DadosOcorrencia>* r = new RegraCapacidadeEquipe();
    delete r;  // pela interface Regra (destrutor virtual)
}

void unit_RegraCapacidadeEquipe_allows(void) {
    repositorio().clear();
    RegraCapacidadeEquipe regra;  // 5 ativas, 1 Pesado por dia
    const Regra<DadosOcorrencia>& r = regra;
    Data dia(2026, 10, 13);
    assert(r.allows(dadosOcorrencia("Rua Treze, 23", dia, Porte::PESADO, 2)));

    // CT-02: a equipe 2 já tem 1 Pesado no dia
    ativa("Rua Treze, 23", dia, Porte::PESADO);
    assert(!r.allows(dadosOcorrencia("Av. JK, 105", dia, Porte::PESADO, 2)));
    assert(r.allows(dadosOcorrencia("Av. JK, 105", Data(2026, 10, 14), Porte::PESADO, 2)));  // outro dia
    assert(r.allows(dadosOcorrencia("Av. JK, 105", dia, Porte::LEVE, 2)));                   // Leve passa
    assert(r.allows(dadosOcorrencia("Av. JK, 105", dia, Porte::PESADO, 3)));                 // outra equipe

    // limite de 5 ativas
    ativa("R1", Data(2026, 10, 15), Porte::LEVE);
    ativa("R2", Data(2026, 10, 16), Porte::LEVE);
    ativa("R3", Data(2026, 10, 17), Porte::LEVE);
    assert(r.allows(dadosOcorrencia("R5", Data(2026, 10, 18), Porte::LEVE, 2)));  // 4 ativas
    ativa("R4", Data(2026, 10, 18), Porte::LEVE);
    assert(!r.allows(dadosOcorrencia("R6", Data(2026, 10, 19), Porte::LEVE, 2)));  // 5 ativas = limite
    repositorio().clear();
}

void unit_RegraCapacidadeEquipe_maxActive(void) {
    assert(RegraCapacidadeEquipe().maxActive() == 5);
    assert(RegraCapacidadeEquipe(2).maxActive() == 2);
}

void unit_RegraCapacidadeEquipe_maxHeavyPerDay(void) {
    assert(RegraCapacidadeEquipe().maxHeavyPerDay() == 1);
    assert(RegraCapacidadeEquipe(5, 3).maxHeavyPerDay() == 3);
}

void run_unit_tests_RegraCapacidadeEquipe(void) {
    unit_RegraCapacidadeEquipe_constructor();
    unit_RegraCapacidadeEquipe_destructor();
    unit_RegraCapacidadeEquipe_allows();
    unit_RegraCapacidadeEquipe_maxActive();
    unit_RegraCapacidadeEquipe_maxHeavyPerDay();
    aprovado("RegraCapacidadeEquipe", 5);
}
