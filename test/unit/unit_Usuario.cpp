#undef NDEBUG
#include <cassert>

#include "unit_Usuario.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/usuario.h"

namespace {
/** Saída: o Cidadão João Silva (id 7) dos casos de uso. */
Usuario joao() {
    return Usuario(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
}
}  // namespace

void unit_Usuario_constructor(void) {
    Usuario vazio;
    assert(vazio.id() == 0 && vazio.name().empty() && vazio.role().empty() && vazio.teamId() == 0);
    Usuario u = joao();
    assert(u.id() == 7 && u.name() == "Joao Silva");
}

void unit_Usuario_copyConstructor(void) {
    Usuario original = joao();
    Usuario copia(original);
    assert(copia.id() == 7 && copia.name() == "Joao Silva" && copia.role() == Papel::CIDADAO);
    original = Usuario();
    assert(copia.id() == 7 && copia.details().bond() == "Comunidade");  // cópia profunda
}

void unit_Usuario_operatorAssign(void) {
    Usuario u = joao();
    Usuario a;
    a = u;
    assert(a.id() == 7 && a.name() == "Joao Silva");
    a = Usuario(8, DadosUsuario("Maria Souza", Data(2001, 8, 3), "Comunidade", Papel::CIDADAO));
    assert(u.id() == 7 && u.name() == "Joao Silva");  // original intacto
    Usuario& mesmo = a;
    a = mesmo;
    assert(a.id() == 8);
}

void unit_Usuario_destructor(void) {
    Usuario* u = new Usuario(joao());
    delete u;  // DadosUsuario é destruído junto (composição)
}

void unit_Usuario_id(void) {
    assert(joao().id() == 7);
    assert(Usuario().id() == 0);
}

void unit_Usuario_details(void) {
    Usuario u = joao();
    const DadosUsuario& d = u.details();
    assert(d.name() == "Joao Silva" && d.birth() == Data(1998, 5, 20) && d.bond() == "Comunidade");
    assert(&u.details() == &d);  // devolve referência ao dado composto
}

void unit_Usuario_name(void) {
    assert(joao().name() == "Joao Silva");
}

void unit_Usuario_role(void) {
    assert(joao().role() == Papel::CIDADAO);
}

void unit_Usuario_teamId(void) {
    assert(joao().teamId() == 0);
    Usuario carlos(100, DadosUsuario("Carlos", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2));
    assert(carlos.teamId() == 2);
}

void run_unit_tests_Usuario(void) {
    unit_Usuario_constructor();
    unit_Usuario_copyConstructor();
    unit_Usuario_operatorAssign();
    unit_Usuario_destructor();
    unit_Usuario_id();
    unit_Usuario_details();
    unit_Usuario_name();
    unit_Usuario_role();
    unit_Usuario_teamId();
    aprovado("Usuario", 9);
}
