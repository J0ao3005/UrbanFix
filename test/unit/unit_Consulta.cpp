#undef NDEBUG
#include <cassert>

#include "unit_Consulta.h"
#include "cenario_teste.h"
#include "../../src/consulta.h"

// Consulta<T, F> é uma INTERFACE (todas as consultas da API têm o nome query e o
// tipo do filtro escolhe qual roda). É testada com uma implementação de teste.

namespace {

int destruidas = 0;

/** Filtro de teste: limite superior. */
struct FiltroMaximo {
    int maximo;
};

/** Implementação de teste: devolve 1..maximo para a sessão 1 e nada para as outras. */
class ConsultaNumeros : public Consulta<int, FiltroMaximo> {
public:
    virtual ~ConsultaNumeros() { ++destruidas; }
    virtual Colecao<int> query(const FiltroMaximo& f, int idSessao) {
        Colecao<int> r;
        if (idSessao != 1) return r;  // fora do escopo: coleção vazia
        for (int i = 1; i <= f.maximo; ++i) r.add(i);
        return r;
    }
};

}  // namespace

void unit_Consulta_constructor(void) {
    ConsultaNumeros c;
    Consulta<int, FiltroMaximo>& interface = c;
    (void)interface;
}

void unit_Consulta_destructor(void) {
    destruidas = 0;
    Consulta<int, FiltroMaximo>* c = new ConsultaNumeros();
    delete c;  // destrutor virtual
    assert(destruidas == 1);
}

void unit_Consulta_query(void) {
    ConsultaNumeros impl;
    Consulta<int, FiltroMaximo>& c = impl;
    FiltroMaximo tres = {3};
    Colecao<int> r = c.query(tres, 1);
    assert(r.size() == 3 && r.at(0) == 1 && r.at(2) == 3);
    assert(c.query(tres, 2).empty());  // outra sessão: vazia, sem erro
}

void run_unit_tests_Consulta(void) {
    unit_Consulta_constructor();
    unit_Consulta_destructor();
    unit_Consulta_query();
    aprovado("Consulta", 3);
}
