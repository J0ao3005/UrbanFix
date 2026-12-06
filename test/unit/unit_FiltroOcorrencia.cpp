#undef NDEBUG
#include <cassert>

#include "unit_FiltroOcorrencia.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/filtro_ocorrencia.h"

namespace {
/** Saída: o filtro do CT-01 de "Consultar ocorrência urbana" (outubro/2026, Confirmada). */
FiltroOcorrencia outubro() {
    return FiltroOcorrencia(Data(2026, 10, 1), Data(2026, 10, 31), SituacaoOcorrencia::CONFIRMADA, 2);
}
}  // namespace

void unit_FiltroOcorrencia_constructor(void) {
    FiltroOcorrencia vazio;
    assert(vazio.start().isNull() && vazio.end().isNull() && vazio.status().empty() && vazio.teamId() == 0);
    FiltroOcorrencia periodo(Data(2026, 11, 1), Data(2026, 11, 30));  // CT-02: sem situação nem equipe
    assert(periodo.status().empty() && periodo.teamId() == 0 && periodo.end() == Data(2026, 11, 30));
}

void unit_FiltroOcorrencia_copyConstructor(void) {
    FiltroOcorrencia original = outubro();
    FiltroOcorrencia copia(original);
    assert(copia.start() == Data(2026, 10, 1) && copia.end() == Data(2026, 10, 31) &&
           copia.status() == SituacaoOcorrencia::CONFIRMADA && copia.teamId() == 2);
    original = FiltroOcorrencia();
    assert(copia.teamId() == 2);  // cópia profunda
}

void unit_FiltroOcorrencia_operatorAssign(void) {
    FiltroOcorrencia a;
    a = outubro();
    assert(a.status() == SituacaoOcorrencia::CONFIRMADA);
    FiltroOcorrencia& mesmo = a;
    a = mesmo;
    assert(a.teamId() == 2);
}

void unit_FiltroOcorrencia_destructor(void) {
    FiltroOcorrencia* f = new FiltroOcorrencia(outubro());
    delete f;
}

void unit_FiltroOcorrencia_start(void) { assert(outubro().start() == Data(2026, 10, 1)); }

void unit_FiltroOcorrencia_end(void) { assert(outubro().end() == Data(2026, 10, 31)); }

void unit_FiltroOcorrencia_status(void) {
    assert(outubro().status() == SituacaoOcorrencia::CONFIRMADA);
    assert(FiltroOcorrencia().status().empty());  // "" = qualquer situação
}

void unit_FiltroOcorrencia_teamId(void) {
    assert(outubro().teamId() == 2);
    assert(FiltroOcorrencia().teamId() == 0);  // 0 = escopo da sessão
}

void run_unit_tests_FiltroOcorrencia(void) {
    unit_FiltroOcorrencia_constructor();
    unit_FiltroOcorrencia_copyConstructor();
    unit_FiltroOcorrencia_operatorAssign();
    unit_FiltroOcorrencia_destructor();
    unit_FiltroOcorrencia_start();
    unit_FiltroOcorrencia_end();
    unit_FiltroOcorrencia_status();
    unit_FiltroOcorrencia_teamId();
    aprovado("FiltroOcorrencia", 8);
}
