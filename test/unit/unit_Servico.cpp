#undef NDEBUG
#include <cassert>

#include "unit_Servico.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/servico.h"

namespace {

const Usuario JOAO(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));

/** Subclasse de teste: expõe os métodos protegidos session() e user(). */
class ServicoTeste : public Servico {
public:
    const Sessao* sessaoDe(int idSessao) const { return session(idSessao); }
    const Usuario* usuarioDe(int idSessao) const { return user(idSessao); }
};

}  // namespace

void unit_Servico_constructor(void) {
    ServicoTeste s;
    assert(s.sessaoDe(1) == 0 && !s.remove(1));  // começa sem sessões
}

void unit_Servico_destructor(void) {
    Sessao sessao(JOAO);
    IServico* s = new Servico();
    int id = s->add(sessao);
    assert(id > 0);
    delete s;  // pela interface: destrutor virtual
    assert(sessao.valid() && &sessao.user() == &JOAO);  // agregação: a Sessao continua existindo
}

void unit_Servico_add(void) {
    Sessao sessao(JOAO), invalida;
    Servico s;
    assert(s.add(invalida) == 0);  // sessão sem usuário é recusada
    int id1 = s.add(sessao);
    int id2 = s.add(sessao);
    assert(id1 > 0 && id2 > id1);  // a mesma sessão pode ser aberta mais de uma vez
    Servico outro;
    int id3 = outro.add(sessao);
    assert(id3 != id1 && id3 != id2);  // ids únicos entre os serviços
}

void unit_Servico_remove(void) {
    Sessao sessao(JOAO);
    Servico s, outro;
    int id = s.add(sessao);
    int idOutro = outro.add(sessao);
    assert(!s.remove(idOutro));  // id de outro serviço não vale aqui
    assert(s.remove(id));
    assert(!s.remove(id));       // já removida
    assert(outro.remove(idOutro));  // encerrar num serviço não afeta o outro
}

void unit_Servico_session(void) {
    Sessao sessao(JOAO);
    ServicoTeste s;
    int id = s.add(sessao);
    assert(s.sessaoDe(id) == &sessao);  // guarda a referência, não uma cópia
    assert(s.sessaoDe(id + 1000) == 0);
    s.remove(id);
    assert(s.sessaoDe(id) == 0);
}

void unit_Servico_user(void) {
    Sessao sessao(JOAO);
    ServicoTeste s;
    int id = s.add(sessao);
    assert(s.usuarioDe(id) == &JOAO);
    assert(s.usuarioDe(0) == 0);
}

void run_unit_tests_Servico(void) {
    unit_Servico_constructor();
    unit_Servico_destructor();
    unit_Servico_add();
    unit_Servico_remove();
    unit_Servico_session();
    unit_Servico_user();
    aprovado("Servico", 6);
}
