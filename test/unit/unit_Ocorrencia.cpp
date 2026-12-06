#undef NDEBUG
#include <cassert>

#include "unit_Ocorrencia.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/ocorrencia.h"

namespace {
/** Saída: a ocorrência 101 ("Buraco na via", equipe 2) aberta pelo Cidadão 7. */
Ocorrencia ocorrencia101() {
    DadosOcorrencia d("Buraco na via", Data(2026, 10, 13), "10:15", "Rua Treze, 23", "buraco.jpg",
                      "Pavimentacao", Porte::PESADO, 2);
    return Ocorrencia(101, 7, d, SituacaoOcorrencia::CONFIRMADA);
}
}  // namespace

void unit_Ocorrencia_constructor(void) {
    Ocorrencia vazia;
    assert(vazia.id() == 0 && vazia.citizenId() == 0 && vazia.teamId() == 0 && vazia.status().empty());
    Ocorrencia o = ocorrencia101();
    assert(o.id() == 101 && o.teamId() == 2);  // a equipe vem dos dados
}

void unit_Ocorrencia_copyConstructor(void) {
    Ocorrencia original = ocorrencia101();
    Ocorrencia copia(original);
    assert(copia.id() == 101 && copia.citizenId() == 7 && copia.teamId() == 2 &&
           copia.status() == SituacaoOcorrencia::CONFIRMADA && copia.details().title() == "Buraco na via");
    original = Ocorrencia();
    assert(copia.id() == 101);  // cópia profunda
}

void unit_Ocorrencia_operatorAssign(void) {
    Ocorrencia a;
    a = ocorrencia101();
    assert(a.id() == 101 && a.weight() == Porte::PESADO);
    Ocorrencia& mesma = a;
    a = mesma;
    assert(a.citizenId() == 7);
}

void unit_Ocorrencia_destructor(void) {
    Ocorrencia* o = new Ocorrencia(ocorrencia101());
    delete o;
}

void unit_Ocorrencia_id(void) { assert(ocorrencia101().id() == 101); }

void unit_Ocorrencia_citizenId(void) { assert(ocorrencia101().citizenId() == 7); }

void unit_Ocorrencia_teamId(void) { assert(ocorrencia101().teamId() == 2); }

void unit_Ocorrencia_details(void) {
    Ocorrencia o = ocorrencia101();
    assert(o.details().place() == "Rua Treze, 23" && o.details().date() == Data(2026, 10, 13));
}

void unit_Ocorrencia_weight(void) { assert(ocorrencia101().weight() == Porte::PESADO); }

void unit_Ocorrencia_status(void) {
    assert(ocorrencia101().status() == SituacaoOcorrencia::CONFIRMADA);
    Ocorrencia realizada(102, 7, ocorrencia101().details(), SituacaoOcorrencia::REALIZADA);
    assert(realizada.status() == SituacaoOcorrencia::REALIZADA);
}

void run_unit_tests_Ocorrencia(void) {
    unit_Ocorrencia_constructor();
    unit_Ocorrencia_copyConstructor();
    unit_Ocorrencia_operatorAssign();
    unit_Ocorrencia_destructor();
    unit_Ocorrencia_id();
    unit_Ocorrencia_citizenId();
    unit_Ocorrencia_teamId();
    unit_Ocorrencia_details();
    unit_Ocorrencia_weight();
    unit_Ocorrencia_status();
    aprovado("Ocorrencia", 10);
}
