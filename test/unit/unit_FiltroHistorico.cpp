#undef NDEBUG
#include <cassert>

#include "unit_FiltroHistorico.h"
#include "cenario_teste.h"
#include "../../src/filtro_historico.h"

namespace {
/** Saída: o filtro do CT-02 de "Consultar histórico de OS" (outubro/2026, cidadão 8). */
FiltroHistorico outubroMaria() { return FiltroHistorico(Data(2026, 10, 1), Data(2026, 10, 31), 8, 2); }
}  // namespace

void unit_FiltroHistorico_constructor(void) {
    FiltroHistorico vazio;
    assert(vazio.start().isNull() && vazio.end().isNull() && vazio.citizenId() == 0 && vazio.teamId() == 0);
    FiltroHistorico periodo(Data(2026, 10, 1), Data(2026, 10, 31));  // CT-01: idCidadao omitido
    assert(periodo.citizenId() == 0 && periodo.teamId() == 0);
}

void unit_FiltroHistorico_copyConstructor(void) {
    FiltroHistorico original = outubroMaria();
    FiltroHistorico copia(original);
    assert(copia.start() == Data(2026, 10, 1) && copia.end() == Data(2026, 10, 31) &&
           copia.citizenId() == 8 && copia.teamId() == 2);
    original = FiltroHistorico();
    assert(copia.citizenId() == 8);  // cópia profunda
}

void unit_FiltroHistorico_operatorAssign(void) {
    FiltroHistorico a;
    a = outubroMaria();
    assert(a.citizenId() == 8);
    FiltroHistorico& mesmo = a;
    a = mesmo;
    assert(a.teamId() == 2);
}

void unit_FiltroHistorico_destructor(void) {
    FiltroHistorico* f = new FiltroHistorico(outubroMaria());
    delete f;
}

void unit_FiltroHistorico_start(void) { assert(outubroMaria().start() == Data(2026, 10, 1)); }

void unit_FiltroHistorico_end(void) { assert(outubroMaria().end() == Data(2026, 10, 31)); }

void unit_FiltroHistorico_citizenId(void) {
    assert(outubroMaria().citizenId() == 8);
    assert(FiltroHistorico().citizenId() == 0);
}

void unit_FiltroHistorico_teamId(void) {
    assert(outubroMaria().teamId() == 2);
    assert(FiltroHistorico().teamId() == 0);
}

void run_unit_tests_FiltroHistorico(void) {
    unit_FiltroHistorico_constructor();
    unit_FiltroHistorico_copyConstructor();
    unit_FiltroHistorico_operatorAssign();
    unit_FiltroHistorico_destructor();
    unit_FiltroHistorico_start();
    unit_FiltroHistorico_end();
    unit_FiltroHistorico_citizenId();
    unit_FiltroHistorico_teamId();
    aprovado("FiltroHistorico", 8);
}
