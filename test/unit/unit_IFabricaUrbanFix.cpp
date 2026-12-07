#undef NDEBUG
#include <cassert>
#if __cplusplus >= 201103L
#include <type_traits>
#endif

#include "unit_IFabricaUrbanFix.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "fabrica_urbanfix.h"
#include "i_fabrica_urbanfix.h"

// Testes da INTERFACE IFabricaUrbanFix: a fábrica é obtida pela função de entrada
// do componente e usada SOMENTE pela interface, como a camada de apresentação faz.

void unit_IFabricaUrbanFix_constructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::is_abstract<IFabricaUrbanFix>::value, "IFabricaUrbanFix deve ser abstrata");
    static_assert(std::is_base_of<IFabricaUrbanFix, FabricaUrbanFix>::value, "FabricaUrbanFix implementa");
#endif
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    assert(f != 0 && f->quantidadeObjetos() == 0);
    delete f;
}

void unit_IFabricaUrbanFix_destructor(void) {
#if __cplusplus >= 201103L
    static_assert(std::has_virtual_destructor<IFabricaUrbanFix>::value, "destrutor virtual");
#endif
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    f->criarServicoUsuarios();
    f->criarServicoOrdensServico();
    delete f;  // pela interface: libera a fábrica e os 2 serviços (sem vazamento)
}

void unit_IFabricaUrbanFix_criarServicoUsuarios(void) {
    CenarioTeste c;
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    IServicoUsuarios& s = f->criarServicoUsuarios();
    Usuario u;
    assert(s.registrar(DadosUsuario("Ana Lima", Data(1990, 3, 2), "Comunidade", Papel::CIDADAO), u, s.add(c.sAdmin)));
    delete f;
}

void unit_IFabricaUrbanFix_criarServicoOcorrencias(void) {
    CenarioTeste c;
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    IServicoOcorrencias& s = f->criarServicoOcorrencias();
    Ocorrencia o;
    assert(s.registrar(dadosOcorrencia("Rua A", Data(2026, 10, 13), Porte::LEVE, 2), o, s.add(c.sJoao)));
    delete f;
}

void unit_IFabricaUrbanFix_criarServicoOrdensServico(void) {
    CenarioTeste c;
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    IServicoOrdensServico& s = f->criarServicoOrdensServico();
    assert(!s.generatePendingAlerts(s.add(c.sMarina)) && s.generatePendingAlerts(s.add(c.sSistema)));
    delete f;
}

void unit_IFabricaUrbanFix_criarRegraCapacidadeEquipe(void) {
    CenarioTeste c;
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    IServicoOcorrencias& s = f->criarServicoOcorrencias();
    s.add(f->criarRegraCapacidadeEquipe(1, 1));  // só 1 ativa por equipe
    int id = s.add(c.sJoao);
    Ocorrencia a, b;
    assert(s.registrar(dadosOcorrencia("Rua A", Data(2026, 10, 13), Porte::LEVE, 2), a, id));
    assert(!s.registrar(dadosOcorrencia("Rua B", Data(2026, 10, 14), Porte::LEVE, 2), b, id));
    delete f;
}

void unit_IFabricaUrbanFix_quantidadeObjetos(void) {
    IFabricaUrbanFix* f = criarFabricaUrbanFix();
    f->criarServicoUsuarios();
    f->criarRegraCapacidadeEquipe(5, 1);
    assert(f->quantidadeObjetos() == 2);
    delete f;
}

void run_unit_tests_IFabricaUrbanFix(void) {
    unit_IFabricaUrbanFix_constructor();
    unit_IFabricaUrbanFix_destructor();
    unit_IFabricaUrbanFix_criarServicoUsuarios();
    unit_IFabricaUrbanFix_criarServicoOcorrencias();
    unit_IFabricaUrbanFix_criarServicoOrdensServico();
    unit_IFabricaUrbanFix_criarRegraCapacidadeEquipe();
    unit_IFabricaUrbanFix_quantidadeObjetos();
    aprovado("IFabricaUrbanFix", 7);
}
