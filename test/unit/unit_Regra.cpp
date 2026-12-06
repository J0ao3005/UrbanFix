#undef NDEBUG
#include <cassert>
#include <string>

#include "unit_Regra.h"
#include "cenario_teste.h"
#include "../../src/dados_ocorrencia.h"
#include "../../src/regra.h"

// Regra<T> é uma INTERFACE (ponto de extensão da prefeitura cliente). Ela é testada
// com uma implementação de teste: se um cliente consegue implementá-la e o código
// que só conhece Regra<T>& chama a versão certa, o contrato está correto.

namespace {

int destruidas = 0;

/** Implementação de teste: aceita só a categoria informada e conta destruições. */
class RegraSoCategoria : public Regra<DadosOcorrencia> {
public:
    explicit RegraSoCategoria(const std::string& categoria) : categoria_(categoria) {}
    virtual ~RegraSoCategoria() { ++destruidas; }
    virtual bool allows(const DadosOcorrencia& d) const { return d.category() == categoria_; }

private:
    std::string categoria_;
};

/** Regra genérica sobre int, para mostrar que o template serve a qualquer tipo. */
class RegraPar : public Regra<int> {
public:
    virtual bool allows(const int& n) const { return n % 2 == 0; }
};

/** Cliente que só conhece a interface. Saída: resultado de regra.allows(dados). */
bool avaliar(const Regra<DadosOcorrencia>& regra, const DadosOcorrencia& dados) { return regra.allows(dados); }

}  // namespace

void unit_Regra_constructor(void) {
    RegraSoCategoria regra("Limpeza");       // o construtor da interface roda na subclasse
    const Regra<DadosOcorrencia>& r = regra;  // e o objeto é usado pela interface
    (void)r;
    RegraPar par;
    (void)par;
}

void unit_Regra_destructor(void) {
    destruidas = 0;
    Regra<DadosOcorrencia>* r = new RegraSoCategoria("Limpeza");
    delete r;  // destrutor virtual: chama o da subclasse
    assert(destruidas == 1);
}

void unit_Regra_allows(void) {
    RegraSoCategoria regra("Limpeza");
    assert(avaliar(regra, dadosOcorrencia("Rua A", Data(2026, 10, 13), "Leve", 2, "Limpeza")));
    assert(!avaliar(regra, dadosOcorrencia("Rua A", Data(2026, 10, 13), "Leve", 2, "Jardinagem")));
    RegraPar par;
    const Regra<int>& r = par;
    assert(r.allows(4) && !r.allows(3));
}

void run_unit_tests_Regra(void) {
    unit_Regra_constructor();
    unit_Regra_destructor();
    unit_Regra_allows();
    aprovado("Regra", 3);
}
