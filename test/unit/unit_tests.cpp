#undef NDEBUG
#include <cassert>

#include "unit_tests.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "fabrica.h"
#include "fabrica_urbanfix.h"
#include "i_fabrica_urbanfix.h"
#include "i_repositorio.h"
#include "regra_capacidade_equipe.h"
#include "repositorio.h"
#include "servico_ocorrencias.h"
#include "servico_ordens_servico.h"
#include "servico_usuarios.h"
#include "utilitarios.h"

void unit_aparar(void) {
    assert(aparar("  Rua Treze, 23 \t\r\n") == "Rua Treze, 23");
    assert(aparar("sem espacos") == "sem espacos");
    assert(aparar("   ").empty() && aparar("").empty());
    assert(aparar(" a b ") == "a b");  // espaços internos ficam
}

void unit_textoParaData(void) {
    Data d;
    assert(textoParaData("13/10/2026", d) && d == Data(2026, 10, 13));
    assert(textoParaData("2026-10-14", d) && d == Data(2026, 10, 14));
    assert(textoParaData("  01/11/2026 ", d) && d == Data(2026, 11, 1));
    assert(textoParaData("", d) && d.isNull());                     // vazio = data nula
    assert(textoParaData("30/02/2026", d) && !d.valid());          // formato certo, calendário não
    d = Data(2026, 1, 1);
    assert(!textoParaData("amanha", d) && d == Data(2026, 1, 1));  // formato inválido: não muda
    assert(!textoParaData("13/10/2026x", d) && !textoParaData("13/10", d));
}

void unit_dentroDoPeriodo(void) {
    Data ini(2026, 10, 1), fim(2026, 10, 31);
    assert(dentroDoPeriodo(Data(2026, 10, 13), ini, fim));
    assert(dentroDoPeriodo(ini, ini, fim) && dentroDoPeriodo(fim, ini, fim));  // limites inclusos
    assert(!dentroDoPeriodo(Data(2026, 9, 30), ini, fim) && !dentroDoPeriodo(Data(2026, 11, 1), ini, fim));
    assert(dentroDoPeriodo(Data(1900, 1, 1), Data(), fim));   // sem início
    assert(dentroDoPeriodo(Data(2999, 1, 1), ini, Data()));   // sem fim
    assert(dentroDoPeriodo(Data(2026, 5, 5), Data(), Data()));
}

void unit_visaoTotal(void) {
    assert(visaoTotal(Papel::GESTOR) && visaoTotal(Papel::ADMINISTRADOR));
    assert(!visaoTotal(Papel::CIDADAO) && !visaoTotal(Papel::EQUIPE_CAMPO) && !visaoTotal(Papel::SISTEMA));
    assert(!visaoTotal(""));
}

void unit_papelCadastravel(void) {
    assert(papelCadastravel(Papel::CIDADAO) && papelCadastravel(Papel::EQUIPE_CAMPO) &&
           papelCadastravel(Papel::GESTOR));
    assert(!papelCadastravel(Papel::ADMINISTRADOR) && !papelCadastravel(Papel::SISTEMA));
    assert(!papelCadastravel("cidadao") && !papelCadastravel(""));  // diferencia maiúsculas
}

void unit_papelComEquipe(void) {
    assert(papelComEquipe(Papel::EQUIPE_CAMPO) && papelComEquipe(Papel::GESTOR));
    assert(!papelComEquipe(Papel::CIDADAO) && !papelComEquipe(Papel::ADMINISTRADOR));
}

void unit_porteValido(void) {
    assert(porteValido(Porte::LEVE) && porteValido(Porte::PESADO));
    assert(!porteValido("Medio") && !porteValido("") && !porteValido("pesado"));
}

void unit_situacaoExecucaoValida(void) {
    assert(situacaoExecucaoValida(SituacaoExecucao::CONCLUIDA));
    assert(situacaoExecucaoValida(SituacaoExecucao::CONCLUIDA_ATRASO));
    assert(situacaoExecucaoValida(SituacaoExecucao::IMPEDIDA));
    assert(!situacaoExecucaoValida("Feita") && !situacaoExecucaoValida(""));
    assert(!situacaoExecucaoValida(SituacaoOcorrencia::REALIZADA));  // situação de ocorrência não serve
}

void unit_repositorio(void) {
    IRepositorio& a = repositorio();
    IRepositorio& b = repositorio();
    assert(&a == &b);  // sempre o mesmo armazenamento
    assert(dynamic_cast<Repositorio*>(&a) == &Repositorio::instance());
    a.clear();
    a.addPendingSla(PendenciaSLA(201, 12, 2));
    assert(Repositorio::instance().findPendingSla(201) != 0);  // gravado pela interface, visto pela classe
    a.clear();
}

void unit_criarServicoUsuarios(void) {
    IServicoUsuarios* a = criarServicoUsuarios();
    IServicoUsuarios* b = criarServicoUsuarios();
    assert(a != 0 && b != 0 && a != b);  // um objeto novo a cada chamada
    assert(dynamic_cast<ServicoUsuarios*>(a) != 0);
    delete a;
    delete b;
}

void unit_criarServicoOcorrencias(void) {
    IServicoOcorrencias* s = criarServicoOcorrencias();
    assert(s != 0 && dynamic_cast<ServicoOcorrencias*>(s) != 0);
    delete s;
}

void unit_criarServicoOrdensServico(void) {
    IServicoOrdensServico* s = criarServicoOrdensServico();
    assert(s != 0 && dynamic_cast<ServicoOrdensServico*>(s) != 0);
    delete s;
}

void unit_criarRegraCapacidadeEquipe(void) {
    Regra<DadosOcorrencia>* padrao = criarRegraCapacidadeEquipe();
    RegraCapacidadeEquipe* concreta = dynamic_cast<RegraCapacidadeEquipe*>(padrao);
    assert(concreta != 0 && concreta->maxActive() == 5 && concreta->maxHeavyPerDay() == 1);
    Regra<DadosOcorrencia>* outra = criarRegraCapacidadeEquipe(3, 2);
    concreta = dynamic_cast<RegraCapacidadeEquipe*>(outra);
    assert(concreta->maxActive() == 3 && concreta->maxHeavyPerDay() == 2);
    delete padrao;
    delete outra;
}

void unit_criarFabricaUrbanFix(void) {
    IFabricaUrbanFix* a = criarFabricaUrbanFix();
    IFabricaUrbanFix* b = criarFabricaUrbanFix();
    assert(a != 0 && b != 0 && a != b);  // fábricas independentes
    assert(dynamic_cast<FabricaUrbanFix*>(a) != 0);
    assert(a->quantidadeObjetos() == 0);
    a->criarServicoUsuarios();
    assert(a->quantidadeObjetos() == 1 && b->quantidadeObjetos() == 0);
    delete a;  // libera a fábrica e o que ela criou
    delete b;
}

void run_unit_tests_globals(void) {
    unit_aparar();
    unit_textoParaData();
    unit_dentroDoPeriodo();
    unit_visaoTotal();
    unit_papelCadastravel();
    unit_papelComEquipe();
    unit_porteValido();
    unit_situacaoExecucaoValida();
    unit_repositorio();
    unit_criarServicoUsuarios();
    unit_criarServicoOcorrencias();
    unit_criarServicoOrdensServico();
    unit_criarRegraCapacidadeEquipe();
    unit_criarFabricaUrbanFix();
    aprovado("funcoes globais", 14);
}
