#undef NDEBUG
#include <cassert>
#if __cplusplus >= 201103L
#include <type_traits>
#endif

#include "unit_IServico.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/i_servico.h"
#include "../../src/servico.h"

// Testes da INTERFACE IServico. Além da classe concreta Servico, uma implementação
// de teste mostra que qualquer classe pode cumprir o contrato e ser usada por quem
// só conhece IServico&.

namespace {

const Usuario JOAO(7, DadosUsuario("Joao Silva", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
int destruidos = 0;

/** Implementação de teste: aceita uma única sessão, com id fixo 42. */
class ServicoUnico : public IServico {
public:
    ServicoUnico() : aberta_(false) {}
    virtual ~ServicoUnico() { ++destruidos; }
    virtual int add(const Sessao& s) {
        if (!s.valid() || aberta_) return 0;
        aberta_ = true;
        return 42;
    }
    virtual bool remove(int id) {
        if (!aberta_ || id != 42) return false;
        aberta_ = false;
        return true;
    }

private:
    bool aberta_;
};

/** Cliente que só conhece a interface: abre e fecha. Saída: true se as duas operações deram certo. */
bool abrirEFechar(IServico& servico, const Sessao& sessao) {
    int id = servico.add(sessao);
    return id > 0 && servico.remove(id);
}

}  // namespace

void unit_IServico_constructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::is_abstract<IServico>::value, "IServico deve ser abstrata");
    static_assert(std::is_base_of<IServico, Servico>::value, "Servico implementa IServico");
#endif
    ServicoUnico s;  // o construtor protegido roda pela subclasse
    IServico& i = s;
    (void)i;
}

void unit_IServico_destructor(void) {
    destruidos = 0;
    IServico* s = new ServicoUnico();
    delete s;  // destrutor virtual
    assert(destruidos == 1);
}

void unit_IServico_add(void) {
    Sessao sessao(JOAO);
    Servico concreta;
    ServicoUnico teste;
    IServico& a = concreta;
    IServico& b = teste;
    assert(a.add(sessao) > 0 && b.add(sessao) == 42);
    assert(a.add(Sessao()) == 0 && b.add(Sessao()) == 0);  // contrato: inválida devolve 0
}

void unit_IServico_remove(void) {
    Sessao sessao(JOAO);
    Servico concreta;
    ServicoUnico teste;
    assert(abrirEFechar(concreta, sessao) && abrirEFechar(teste, sessao));
    IServico& a = concreta;
    assert(!a.remove(987654));  // contrato: id desconhecido devolve false
}

void run_unit_tests_IServico(void) {
    unit_IServico_constructor();
    unit_IServico_destructor();
    unit_IServico_add();
    unit_IServico_remove();
    aprovado("IServico", 4);
}
