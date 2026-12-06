#undef NDEBUG
#include <cassert>
#if __cplusplus >= 201103L
#include <type_traits>
#endif

#include "unit_IServicoUsuarios.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/fabrica.h"
#include "../../src/i_repositorio.h"
#include "../../src/servico_usuarios.h"

// Testes da INTERFACE IServicoUsuarios: o serviço é criado pela fábrica e usado
// SOMENTE pela interface, como a aplicação faz.

namespace {
const Usuario ADMIN(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR));

/** Regra de teste: recusa qualquer cadastro. */
class RegraNenhum : public Regra<DadosUsuario> {
public:
    virtual bool allows(const DadosUsuario&) const { return false; }
};
}  // namespace

void unit_IServicoUsuarios_constructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::is_abstract<IServicoUsuarios>::value, "IServicoUsuarios deve ser abstrata");
    static_assert(std::is_base_of<IServico, IServicoUsuarios>::value, "estende IServico");
    static_assert(std::is_base_of<IServicoUsuarios, ServicoUsuarios>::value, "ServicoUsuarios implementa");
#endif
    IServicoUsuarios* s = criarServicoUsuarios();
    assert(s != 0 && dynamic_cast<ServicoUsuarios*>(s) != 0);
    delete s;
}

void unit_IServicoUsuarios_destructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::has_virtual_destructor<IServicoUsuarios>::value, "destrutor virtual");
#endif
    IServicoUsuarios* s = criarServicoUsuarios();
    Sessao sessao(ADMIN);
    s->add(sessao);
    delete s;  // delete pela interface libera a classe concreta inteira
    assert(sessao.valid());
}

void unit_IServicoUsuarios_registrar(void) {
    repositorio().clear();
    IServicoUsuarios* s = criarServicoUsuarios();
    Sessao sessao(ADMIN);
    int id = s->add(sessao);  // add(Sessao) visível pela interface (using IServico::add)
    Usuario u;
    assert(s->registrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), u, id));
    assert(u.id() == 100);
    Usuario d;
    assert(!s->registrar(DadosUsuario("Carlos Mendes", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), d, id));
    assert(d.id() == 0);
    delete s;
    repositorio().clear();
}

void unit_IServicoUsuarios_add(void) {
    repositorio().clear();
    IServicoUsuarios* s = criarServicoUsuarios();
    RegraNenhum nenhum;
    s->add(nenhum);
    Sessao sessao(ADMIN);
    int id = s->add(sessao);
    Usuario u;
    assert(!s->registrar(DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO), u, id));
    delete s;
    repositorio().clear();
}

void run_unit_tests_IServicoUsuarios(void) {
    unit_IServicoUsuarios_constructor();
    unit_IServicoUsuarios_destructor();
    unit_IServicoUsuarios_registrar();
    unit_IServicoUsuarios_add();
    aprovado("IServicoUsuarios", 4);
}
