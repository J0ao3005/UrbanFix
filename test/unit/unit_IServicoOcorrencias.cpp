#undef NDEBUG
#include <cassert>
#if __cplusplus >= 201103L
#include <type_traits>
#endif

#include "unit_IServicoOcorrencias.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/fabrica.h"
#include "../../src/servico_ocorrencias.h"

// Testes da INTERFACE IServicoOcorrencias: criação pela fábrica e uso somente pela interface.

void unit_IServicoOcorrencias_constructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::is_abstract<IServicoOcorrencias>::value, "IServicoOcorrencias deve ser abstrata");
    static_assert(std::is_base_of<IServico, IServicoOcorrencias>::value, "estende IServico");
    static_assert(std::is_base_of<Consulta<Ocorrencia, FiltroOcorrencia>, IServicoOcorrencias>::value,
                  "estende Consulta<Ocorrencia, FiltroOcorrencia>");
    static_assert(std::is_base_of<IServicoOcorrencias, ServicoOcorrencias>::value, "ServicoOcorrencias implementa");
#endif
    IServicoOcorrencias* s = criarServicoOcorrencias();
    assert(s != 0 && dynamic_cast<ServicoOcorrencias*>(s) != 0);
    delete s;
}

void unit_IServicoOcorrencias_destructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::has_virtual_destructor<IServicoOcorrencias>::value, "destrutor virtual");
#endif
    Consulta<Ocorrencia, FiltroOcorrencia>* consulta = criarServicoOcorrencias();
    delete consulta;  // também pode ser liberado pela interface Consulta
}

void unit_IServicoOcorrencias_registrar(void) {
    CenarioTeste c;
    IServicoOcorrencias* s = criarServicoOcorrencias();
    int id = s->add(c.sJoao);
    Ocorrencia o;
    assert(s->registrar(dadosOcorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), o, id));
    assert(o.status() == SituacaoOcorrencia::CONFIRMADA);
    Ocorrencia semFoto;
    assert(!s->registrar(dadosOcorrencia("Rua Dois", Data(2026, 10, 13), Porte::LEVE, 2, "Limpeza", ""), semFoto, id));
    assert(semFoto.id() == 0);
    delete s;
}

void unit_IServicoOcorrencias_query(void) {
    CenarioTeste c;
    IServicoOcorrencias* s = criarServicoOcorrencias();
    int idJoao = s->add(c.sJoao);
    Ocorrencia o;
    s->registrar(dadosOcorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), o, idJoao);
    Consulta<Ocorrencia, FiltroOcorrencia>& consulta = *s;  // a mesma operação pela interface Consulta
    assert(consulta.query(FiltroOcorrencia(), idJoao).size() == 1);
    assert(s->query(FiltroOcorrencia(), idJoao + 1000).empty());
    delete s;
}

void unit_IServicoOcorrencias_add(void) {
    CenarioTeste c;
    IServicoOcorrencias* s = criarServicoOcorrencias();
    Regra<DadosOcorrencia>* capacidade = criarRegraCapacidadeEquipe(1, 1);  // só 1 ativa por equipe
    s->add(*capacidade);
    int id = s->add(c.sJoao);
    Ocorrencia a, b;
    assert(s->registrar(dadosOcorrencia("Rua A", Data(2026, 10, 13), Porte::LEVE, 2), a, id));
    assert(!s->registrar(dadosOcorrencia("Rua B", Data(2026, 10, 14), Porte::LEVE, 2), b, id));
    delete s;
    delete capacidade;
}

void run_unit_tests_IServicoOcorrencias(void) {
    unit_IServicoOcorrencias_constructor();
    unit_IServicoOcorrencias_destructor();
    unit_IServicoOcorrencias_registrar();
    unit_IServicoOcorrencias_query();
    unit_IServicoOcorrencias_add();
    aprovado("IServicoOcorrencias", 5);
}
