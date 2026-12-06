#undef NDEBUG
#include <cassert>

#include "unit_PendenciaSLA.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/pendencia_sla.h"

void unit_PendenciaSLA_constructor(void) {
    PendenciaSLA vazia;
    assert(vazia.id() == 0 && vazia.occurrenceId() == 0 && vazia.teamId() == 0);
    assert(vazia.status() == SituacaoPendencia::ABERTA);  // estado padrão
    PendenciaSLA p(201, 12, 2);  // CT-01 de "Alertar sobre pendência de SLA"
    assert(p.id() == 201 && p.status() == SituacaoPendencia::ABERTA);
    PendenciaSLA tratada(202, 13, 2, SituacaoPendencia::TRATADA);
    assert(tratada.status() == SituacaoPendencia::TRATADA);
}

void unit_PendenciaSLA_copyConstructor(void) {
    PendenciaSLA original(201, 12, 2);
    PendenciaSLA copia(original);
    assert(copia.id() == 201 && copia.occurrenceId() == 12 && copia.teamId() == 2);
    original.setStatus(SituacaoPendencia::TRATADA);
    assert(copia.status() == SituacaoPendencia::ABERTA);  // cópia profunda
}

void unit_PendenciaSLA_operatorAssign(void) {
    PendenciaSLA a;
    a = PendenciaSLA(201, 12, 2, SituacaoPendencia::TRATADA);
    assert(a.id() == 201 && a.status() == SituacaoPendencia::TRATADA);
    PendenciaSLA& mesma = a;
    a = mesma;
    assert(a.teamId() == 2);
}

void unit_PendenciaSLA_destructor(void) {
    PendenciaSLA* p = new PendenciaSLA(201, 12, 2);
    delete p;
}

void unit_PendenciaSLA_id(void) { assert(PendenciaSLA(201, 12, 2).id() == 201); }

void unit_PendenciaSLA_occurrenceId(void) { assert(PendenciaSLA(201, 12, 2).occurrenceId() == 12); }

void unit_PendenciaSLA_teamId(void) { assert(PendenciaSLA(201, 12, 2).teamId() == 2); }

void unit_PendenciaSLA_status(void) {
    assert(PendenciaSLA(201, 12, 2).status() == SituacaoPendencia::ABERTA);
    assert(PendenciaSLA(201, 12, 2, SituacaoPendencia::TRATADA).status() == SituacaoPendencia::TRATADA);
}

void unit_PendenciaSLA_setStatus(void) {
    PendenciaSLA p(201, 12, 2);
    p.setStatus(SituacaoPendencia::TRATADA);
    assert(p.status() == SituacaoPendencia::TRATADA);
    p.setStatus(SituacaoPendencia::ABERTA);
    assert(p.status() == SituacaoPendencia::ABERTA);
    assert(p.id() == 201 && p.occurrenceId() == 12);  // o resto não muda
}

void run_unit_tests_PendenciaSLA(void) {
    unit_PendenciaSLA_constructor();
    unit_PendenciaSLA_copyConstructor();
    unit_PendenciaSLA_operatorAssign();
    unit_PendenciaSLA_destructor();
    unit_PendenciaSLA_id();
    unit_PendenciaSLA_occurrenceId();
    unit_PendenciaSLA_teamId();
    unit_PendenciaSLA_status();
    unit_PendenciaSLA_setStatus();
    aprovado("PendenciaSLA", 9);
}
