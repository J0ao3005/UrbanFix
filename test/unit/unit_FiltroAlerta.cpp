#undef NDEBUG
#include <cassert>

#include "unit_FiltroAlerta.h"
#include "cenario_teste.h"
#include "../../src/filtro_alerta.h"

// FiltroAlerta não tem critérios (a Sessao delimita os alertas); os testes
// garantem que a forma canônica funciona e pode ser usada por valor.

void unit_FiltroAlerta_constructor(void) {
    FiltroAlerta f;
    FiltroAlerta temporario = FiltroAlerta();
    (void)f;
    (void)temporario;
}

void unit_FiltroAlerta_copyConstructor(void) {
    FiltroAlerta original;
    FiltroAlerta copia(original);
    (void)copia;
}

void unit_FiltroAlerta_operatorAssign(void) {
    FiltroAlerta a, b;
    FiltroAlerta& r = (a = b);
    assert(&r == &a);  // devolve referência ao próprio objeto
    FiltroAlerta& mesmo = a;
    a = mesmo;  // auto-atribuição
}

void unit_FiltroAlerta_destructor(void) {
    FiltroAlerta* f = new FiltroAlerta();
    delete f;
}

void run_unit_tests_FiltroAlerta(void) {
    unit_FiltroAlerta_constructor();
    unit_FiltroAlerta_copyConstructor();
    unit_FiltroAlerta_operatorAssign();
    unit_FiltroAlerta_destructor();
    aprovado("FiltroAlerta", 4);
}
