#undef NDEBUG
#include <cassert>

#include "unit_Sessao.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/sessao.h"

namespace {
const Usuario JOAO(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
}  // namespace

void unit_Sessao_constructor(void) {
    Sessao vazia;
    assert(!vazia.valid());
    Sessao s(JOAO);
    assert(s.valid() && &s.user() == &JOAO);  // referencia, não copia
}

void unit_Sessao_copyConstructor(void) {
    Sessao s(JOAO);
    Sessao copia(s);
    assert(copia.valid() && &copia.user() == &JOAO);  // cópia rasa: mesmo Usuario
}

void unit_Sessao_operatorAssign(void) {
    Sessao s(JOAO);
    Sessao a;
    a = s;
    assert(a.valid() && &a.user() == &JOAO);
    Sessao& mesma = a;
    a = mesma;
    assert(&a.user() == &JOAO);
    a = Sessao();
    assert(!a.valid());
}

void unit_Sessao_destructor(void) {
    Usuario u(9, DadosUsuario("Temp", Data(1990, 1, 1), "Comunidade", Papel::CIDADAO));
    {
        Sessao s(u);
    }
    assert(u.id() == 9 && u.name() == "Temp");  // a Sessao não destrói o Usuario
}

void unit_Sessao_valid(void) {
    assert(!Sessao().valid());
    assert(Sessao(JOAO).valid());
}

void unit_Sessao_user(void) {
    Sessao s(JOAO);
    assert(s.user().id() == 7 && s.user().name() == "Joao Silva");
    Sessao vazia;
    assert(vazia.user().id() == 0);  // sessão inválida: usuário vazio, sem ponteiro nulo
}

void run_unit_tests_Sessao(void) {
    unit_Sessao_constructor();
    unit_Sessao_copyConstructor();
    unit_Sessao_operatorAssign();
    unit_Sessao_destructor();
    unit_Sessao_valid();
    unit_Sessao_user();
    aprovado("Sessao", 6);
}
