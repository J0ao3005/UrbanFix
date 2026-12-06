#undef NDEBUG
#include <cassert>

#include "unit_ServicoUsuarios.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/i_repositorio.h"
#include "../../src/servico_usuarios.h"

namespace {

/** Regra de teste da prefeitura: recusa vínculo diferente de "Prefeitura" e "Comunidade". */
class RegraVinculo : public Regra<DadosUsuario> {
public:
    virtual bool allows(const DadosUsuario& d) const {
        return d.bond() == "Prefeitura" || d.bond() == "Comunidade";
    }
};

const Usuario ADMIN(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR));

/** Saída: os dados de Carlos Mendes do CT-01. */
DadosUsuario carlos() {
    return DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2);
}

}  // namespace

void unit_ServicoUsuarios_constructor(void) {
    repositorio().clear();
    ServicoUsuarios s;
    Sessao sessao(ADMIN);
    int id = s.add(sessao);  // nasce sem sessões e sem regras, pronto para uso
    Usuario u;
    assert(id > 0 && s.registrar(carlos(), u, id));
    repositorio().clear();
}

void unit_ServicoUsuarios_destructor(void) {
    RegraVinculo regra;
    IServicoUsuarios* s = new ServicoUsuarios();
    s->add(regra);
    delete s;  // não destrói a regra (pertence à aplicação)
    assert(regra.allows(carlos()));
}

void unit_ServicoUsuarios_add(void) {
    repositorio().clear();
    ServicoUsuarios s;
    Sessao sessao(ADMIN);
    int id = s.add(sessao);  // add(Sessao), herdado de Servico, continua visível
    RegraVinculo regra;
    s.add(regra);            // add(Regra) pluga a regra da prefeitura
    Usuario u;
    assert(!s.registrar(DadosUsuario("Ana Lima", Data(1990, 3, 2), "ONG", Papel::CIDADAO), u, id));
    assert(u.id() == 0);
    assert(s.registrar(DadosUsuario("Ana Lima", Data(1990, 3, 2), "Comunidade", Papel::CIDADAO), u, id));
    repositorio().clear();
}

void unit_ServicoUsuarios_registrar(void) {
    repositorio().clear();
    ServicoUsuarios s;
    Sessao sessaoAdmin(ADMIN);
    int idAdmin = s.add(sessaoAdmin);

    // CT-01: Administrador cadastra Carlos (Equipe de Campo, equipe 2)
    Usuario novo;
    assert(s.registrar(carlos(), novo, idAdmin));
    assert(novo.id() == 100 && novo.role() == Papel::EQUIPE_CAMPO && novo.teamId() == 2);
    assert(repositorio().findUser(100) != 0);

    // CT-02: mesmo nome e mesma data de nascimento -> recusado, saída não muda
    Usuario repetido;
    assert(!s.registrar(carlos(), repetido, idAdmin));
    assert(repetido.id() == 0 && repositorio().users().size() == 1);

    // validações 2, 3 e 4
    Usuario x;
    assert(!s.registrar(DadosUsuario("", Data(1990, 1, 1), "Prefeitura", Papel::CIDADAO), x, idAdmin));
    assert(!s.registrar(DadosUsuario("Bia", Data(1990, 1, 1), "", Papel::CIDADAO), x, idAdmin));
    assert(!s.registrar(DadosUsuario("Bia", Data(1990, 2, 30), "Comunidade", Papel::CIDADAO), x, idAdmin));
    assert(!s.registrar(DadosUsuario("Bia", Data(2999, 1, 1), "Comunidade", Papel::CIDADAO), x, idAdmin));  // futuro
    assert(!s.registrar(DadosUsuario("Bia", Data(1990, 1, 1), "Prefeitura", Papel::ADMINISTRADOR), x, idAdmin));
    assert(!s.registrar(DadosUsuario("Bia", Data(1990, 1, 1), "Prefeitura", Papel::EQUIPE_CAMPO, 0), x, idAdmin));
    assert(!s.registrar(DadosUsuario("Bia", Data(1990, 1, 1), "Comunidade", Papel::CIDADAO, 3), x, idAdmin));
    assert(x.id() == 0);

    // validação 1: só o Administrador cadastra
    Sessao sessaoCarlos(novo);
    int idCarlos = s.add(sessaoCarlos);
    assert(!s.registrar(DadosUsuario("Eva", Data(2000, 1, 1), "Comunidade", Papel::CIDADAO), x, idCarlos));
    assert(!s.registrar(DadosUsuario("Eva", Data(2000, 1, 1), "Comunidade", Papel::CIDADAO), x, 999999));
    assert(repositorio().users().size() == 1);
    repositorio().clear();
}

void run_unit_tests_ServicoUsuarios(void) {
    unit_ServicoUsuarios_constructor();
    unit_ServicoUsuarios_destructor();
    unit_ServicoUsuarios_add();
    unit_ServicoUsuarios_registrar();
    aprovado("ServicoUsuarios", 4);
}
