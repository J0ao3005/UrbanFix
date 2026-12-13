#undef NDEBUG
#include <cassert>

#include "unit_tests.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "conversor_registros.h"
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

// ------------------------------------------------------------------ conversão entidade <-> registro (Sprint 10)

void unit_dataParaRegistro(void) {
    assert(dataParaRegistro(Data(2026, 3, 7)) == "2026-03-07");
    assert(dataParaRegistro(Data()).empty());  // data nula vira texto vazio
}

void unit_registroParaData(void) {
    assert(registroParaData("2026-03-07") == Data(2026, 3, 7));
    assert(registroParaData("07/03/2026") == Data(2026, 3, 7));
    assert(registroParaData("").isNull());
    assert(registroParaData("2026-02-30").isNull());  // dia inexistente: nula
    assert(registroParaData("texto").isNull());
}

void unit_paraRegistro(void) {
    RegistroUsuario u = paraRegistro(Usuario(7, DadosUsuario("Ana", Data(1990, 1, 2), "Comunidade", Papel::CIDADAO)));
    assert(u.id == 7 && u.nome == "Ana" && u.nascimento == "1990-01-02" && u.vinculo == "Comunidade" &&
           u.papel == Papel::CIDADAO && u.idEquipe == 0);

    const DadosOcorrencia d("Buraco", Data(2026, 10, 13), "10:15", "Rua A", "b.jpg", "Pavimentacao", Porte::PESADO, 2);
    RegistroOcorrencia o = paraRegistro(Ocorrencia(9, 7, d, SituacaoOcorrencia::CONFIRMADA));
    assert(o.id == 9 && o.idCidadao == 7 && o.titulo == "Buraco" && o.data == "2026-10-13" &&
           o.horario == "10:15" && o.local == "Rua A" && o.foto == "b.jpg" && o.categoria == "Pavimentacao" &&
           o.porte == Porte::PESADO && o.idEquipe == 2 && o.situacao == SituacaoOcorrencia::CONFIRMADA);

    ExecucaoOS ex(9, SituacaoExecucao::CONCLUIDA, "r.jpg", Data(2026, 10, 14), "08:00");
    ex.attach(2, 1800000000L);
    RegistroExecucao e = paraRegistro(ex);
    assert(e.idOcorrencia == 9 && e.situacao == SituacaoExecucao::CONCLUIDA && e.foto == "r.jpg" &&
           e.data == "2026-10-14" && e.horario == "08:00" && e.idEquipe == 2 && e.registradaEm == 1800000000L);

    RegistroPendencia p = paraRegistro(PendenciaSLA(11, 9, 2, SituacaoPendencia::TRATADA));
    assert(p.id == 11 && p.idOcorrencia == 9 && p.idEquipe == 2 && p.estado == SituacaoPendencia::TRATADA);

    RegistroAlerta a = paraRegistro(Alerta(7, 11));
    assert(a.idDestinatario == 7 && a.idPendencia == 11);
}

void unit_paraUsuario(void) {
    RegistroUsuario r;
    r.id = 5; r.nome = "Carlos"; r.nascimento = "1985-05-10"; r.vinculo = "Prefeitura";
    r.papel = Papel::EQUIPE_CAMPO; r.idEquipe = 2;
    Usuario u = paraUsuario(r);
    assert(u.id() == 5 && u.name() == "Carlos" && u.details().birth() == Data(1985, 5, 10) &&
           u.role() == Papel::EQUIPE_CAMPO && u.teamId() == 2);
    assert(paraRegistro(u).nascimento == r.nascimento);  // ida e volta
}

void unit_paraOcorrencia(void) {
    RegistroOcorrencia r;
    r.id = 9; r.idCidadao = 7; r.titulo = "Poste"; r.data = "2026-10-13"; r.horario = "21:00";
    r.local = "Praca"; r.foto = "p.jpg"; r.categoria = "Iluminacao"; r.porte = Porte::LEVE;
    r.idEquipe = 3; r.situacao = SituacaoOcorrencia::REALIZADA;
    Ocorrencia o = paraOcorrencia(r);
    assert(o.id() == 9 && o.citizenId() == 7 && o.teamId() == 3 && o.status() == SituacaoOcorrencia::REALIZADA);
    assert(o.details().date() == Data(2026, 10, 13) && o.details().place() == "Praca" && o.weight() == Porte::LEVE);
    RegistroOcorrencia volta = paraRegistro(o);
    assert(volta.titulo == r.titulo && volta.horario == r.horario && volta.foto == r.foto && volta.categoria == r.categoria);
}

void unit_paraExecucao(void) {
    RegistroExecucao r;
    r.idOcorrencia = 9; r.situacao = SituacaoExecucao::IMPEDIDA; r.foto = "i.jpg";
    r.idEquipe = 3; r.registradaEm = 1800000000L;  // sem data e horário informados
    ExecucaoOS e = paraExecucao(r);
    assert(e.occurrenceId() == 9 && e.status() == SituacaoExecucao::IMPEDIDA && e.proofPhoto() == "i.jpg");
    assert(e.date().isNull() && e.time().empty() && e.teamId() == 3 && e.recordedAt() == 1800000000L);
    RegistroExecucao nova;  // sem equipe nem instante: não anexa
    nova.idOcorrencia = 1;
    assert(paraExecucao(nova).teamId() == 0 && paraExecucao(nova).recordedAt() == 0);
}

void unit_paraPendencia(void) {
    RegistroPendencia r;
    r.id = 11; r.idOcorrencia = 9; r.idEquipe = 2; r.estado = SituacaoPendencia::ABERTA;
    PendenciaSLA p = paraPendencia(r);
    assert(p.id() == 11 && p.occurrenceId() == 9 && p.teamId() == 2 && p.status() == SituacaoPendencia::ABERTA);
}

void unit_paraAlerta(void) {
    RegistroAlerta r;
    r.idDestinatario = 7; r.idPendencia = 11;
    Alerta a = paraAlerta(r);
    assert(a.recipientId() == 7 && a.pendingSlaId() == 11);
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
    unit_dataParaRegistro();
    unit_registroParaData();
    unit_paraRegistro();
    unit_paraUsuario();
    unit_paraOcorrencia();
    unit_paraExecucao();
    unit_paraPendencia();
    unit_paraAlerta();
    aprovado("funcoes globais", 22);
}
