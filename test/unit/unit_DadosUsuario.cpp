#undef NDEBUG
#include <cassert>

#include "unit_DadosUsuario.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/dados_usuario.h"

namespace {
/** Saída: os dados de Carlos Mendes do CT-01 de "Cadastrar usuário". */
DadosUsuario carlos() {
    return DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2);
}
}  // namespace

void unit_DadosUsuario_constructor(void) {
    DadosUsuario vazio;
    assert(vazio.name().empty() && vazio.bond().empty() && vazio.role().empty());
    assert(vazio.birth().isNull() && vazio.teamId() == 0);
    DadosUsuario d = carlos();
    assert(d.name() == "Carlos Mendes" && d.teamId() == 2);
    DadosUsuario cidadao("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO);
    assert(cidadao.teamId() == 0);  // equipe padrão
}

void unit_DadosUsuario_copyConstructor(void) {
    DadosUsuario original = carlos();
    DadosUsuario copia(original);
    assert(copia.name() == original.name() && copia.birth() == original.birth() &&
           copia.bond() == original.bond() && copia.role() == original.role() &&
           copia.teamId() == original.teamId());
    original = DadosUsuario();
    assert(copia.name() == "Carlos Mendes");  // cópia profunda
}

void unit_DadosUsuario_operatorAssign(void) {
    DadosUsuario a;
    a = carlos();
    assert(a.name() == "Carlos Mendes" && a.teamId() == 2);
    DadosUsuario& mesma = a;
    a = mesma;
    assert(a.role() == Papel::EQUIPE_CAMPO);
}

void unit_DadosUsuario_destructor(void) {
    DadosUsuario* d = new DadosUsuario(carlos());
    delete d;
}

void unit_DadosUsuario_name(void) {
    assert(carlos().name() == "Carlos Mendes");
}

void unit_DadosUsuario_birth(void) {
    assert(carlos().birth() == Data(1992, 7, 15));
}

void unit_DadosUsuario_bond(void) {
    assert(carlos().bond() == "Prefeitura");
}

void unit_DadosUsuario_role(void) {
    assert(carlos().role() == Papel::EQUIPE_CAMPO);
}

void unit_DadosUsuario_teamId(void) {
    assert(carlos().teamId() == 2);
    assert(DadosUsuario("Ana", Data(1990, 1, 1), "Comunidade", Papel::CIDADAO).teamId() == 0);
}

void run_unit_tests_DadosUsuario(void) {
    unit_DadosUsuario_constructor();
    unit_DadosUsuario_copyConstructor();
    unit_DadosUsuario_operatorAssign();
    unit_DadosUsuario_destructor();
    unit_DadosUsuario_name();
    unit_DadosUsuario_birth();
    unit_DadosUsuario_bond();
    unit_DadosUsuario_role();
    unit_DadosUsuario_teamId();
    aprovado("DadosUsuario", 9);
}
