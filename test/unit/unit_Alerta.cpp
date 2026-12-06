#undef NDEBUG
#include <cassert>

#include "unit_Alerta.h"
#include "cenario_teste.h"
#include "../../src/alerta.h"

void unit_Alerta_constructor(void) {
    Alerta vazio;
    assert(vazio.recipientId() == 0 && vazio.pendingSlaId() == 0);
    Alerta a(3, 201);  // CT-01: Alerta(idDestinatario = 3, idPendenciaSLA = 201)
    assert(a.recipientId() == 3 && a.pendingSlaId() == 201);
}

void unit_Alerta_copyConstructor(void) {
    Alerta original(3, 201);
    Alerta copia(original);
    assert(copia.recipientId() == 3 && copia.pendingSlaId() == 201);
    original = Alerta();
    assert(copia.recipientId() == 3);  // cópia profunda
}

void unit_Alerta_operatorAssign(void) {
    Alerta a;
    a = Alerta(3, 201);
    assert(a.pendingSlaId() == 201);
    Alerta& mesmo = a;
    a = mesmo;
    assert(a.recipientId() == 3);
}

void unit_Alerta_destructor(void) {
    Alerta* a = new Alerta(3, 201);
    delete a;
}

void unit_Alerta_recipientId(void) { assert(Alerta(3, 201).recipientId() == 3); }

void unit_Alerta_pendingSlaId(void) { assert(Alerta(3, 201).pendingSlaId() == 201); }

void run_unit_tests_Alerta(void) {
    unit_Alerta_constructor();
    unit_Alerta_copyConstructor();
    unit_Alerta_operatorAssign();
    unit_Alerta_destructor();
    unit_Alerta_recipientId();
    unit_Alerta_pendingSlaId();
    aprovado("Alerta", 6);
}
