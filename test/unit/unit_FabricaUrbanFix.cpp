#undef NDEBUG
#include <cassert>

#include "unit_FabricaUrbanFix.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "fabrica_urbanfix.h"
#include "regra_capacidade_equipe.h"
#include "servico_ocorrencias.h"
#include "servico_ordens_servico.h"
#include "servico_usuarios.h"

// A destruição dos objetos pela fábrica é conferida também pelo LeakSanitizer
// (make com -fsanitize=address): nenhum objeto criado pela fábrica pode vazar.

void unit_FabricaUrbanFix_constructor(void) {
    FabricaUrbanFix f;
    assert(f.quantidadeObjetos() == 0);  // nasce vazia
}

void unit_FabricaUrbanFix_destructor(void) {
    CenarioTeste c;
    IFabricaUrbanFix* f = new FabricaUrbanFix();
    IServicoUsuarios& usuarios = f->criarServicoUsuarios();
    IServicoOcorrencias& ocorrencias = f->criarServicoOcorrencias();
    Regra<DadosOcorrencia>& regra = f->criarRegraCapacidadeEquipe(5, 1);
    ocorrencias.add(regra);
    usuarios.add(c.sAdmin);  // os serviços guardam só referências às Sessoes
    assert(f->quantidadeObjetos() == 3);
    delete f;  // destrói os 3 objetos (ordem inversa); as Sessoes continuam válidas
    assert(c.sAdmin.valid() && c.admin.id() == 1);
}

void unit_FabricaUrbanFix_criarServicoUsuarios(void) {
    CenarioTeste c;
    FabricaUrbanFix f;
    IServicoUsuarios& a = f.criarServicoUsuarios();
    IServicoUsuarios& b = f.criarServicoUsuarios();
    assert(&a != &b && f.quantidadeObjetos() == 2);  // um objeto novo a cada chamada
    assert(dynamic_cast<ServicoUsuarios*>(&a) != 0);
    Usuario u;
    int id = a.add(c.sAdmin);
    assert(a.registrar(DadosUsuario("Ana Lima", Data(1990, 3, 2), "Comunidade", Papel::CIDADAO), u, id));
}

void unit_FabricaUrbanFix_criarServicoOcorrencias(void) {
    CenarioTeste c;
    FabricaUrbanFix f;
    IServicoOcorrencias& s = f.criarServicoOcorrencias();
    assert(dynamic_cast<ServicoOcorrencias*>(&s) != 0 && f.quantidadeObjetos() == 1);
    Ocorrencia o;
    assert(s.registrar(dadosOcorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), o, s.add(c.sJoao)));
}

void unit_FabricaUrbanFix_criarServicoOrdensServico(void) {
    CenarioTeste c;
    FabricaUrbanFix f;
    IServicoOrdensServico& s = f.criarServicoOrdensServico();
    assert(dynamic_cast<ServicoOrdensServico*>(&s) != 0 && f.quantidadeObjetos() == 1);
    assert(s.generatePendingAlerts(s.add(c.sSistema)));
}

void unit_FabricaUrbanFix_criarRegraCapacidadeEquipe(void) {
    FabricaUrbanFix f;
    Regra<DadosOcorrencia>& r = f.criarRegraCapacidadeEquipe(3, 2);
    RegraCapacidadeEquipe* concreta = dynamic_cast<RegraCapacidadeEquipe*>(&r);
    assert(concreta != 0 && concreta->maxActive() == 3 && concreta->maxHeavyPerDay() == 2);
    assert(f.quantidadeObjetos() == 1);
}

void unit_FabricaUrbanFix_quantidadeObjetos(void) {
    FabricaUrbanFix f;
    assert(f.quantidadeObjetos() == 0);
    f.criarServicoUsuarios();
    f.criarServicoOcorrencias();
    f.criarServicoOrdensServico();
    f.criarRegraCapacidadeEquipe(5, 1);
    assert(f.quantidadeObjetos() == 4);
}

void run_unit_tests_FabricaUrbanFix(void) {
    unit_FabricaUrbanFix_constructor();
    unit_FabricaUrbanFix_destructor();
    unit_FabricaUrbanFix_criarServicoUsuarios();
    unit_FabricaUrbanFix_criarServicoOcorrencias();
    unit_FabricaUrbanFix_criarServicoOrdensServico();
    unit_FabricaUrbanFix_criarRegraCapacidadeEquipe();
    unit_FabricaUrbanFix_quantidadeObjetos();
    aprovado("FabricaUrbanFix", 7);
}
