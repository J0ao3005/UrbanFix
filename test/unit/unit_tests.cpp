#include "unit_tests.h"

#include <cassert>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>

#include "../../src/alerta.h"
#include "../../src/colecao.h"
#include "../../src/constantes.h"
#include "../../src/dados_ocorrencia.h"
#include "../../src/dados_usuario.h"
#include "../../src/data.h"
#include "../../src/execucao_os.h"
#include "../../src/filtro_alerta.h"
#include "../../src/filtro_historico.h"
#include "../../src/filtro_ocorrencia.h"
#include "../../src/ocorrencia.h"
#include "../../src/pendencia_sla.h"
#include "../../src/regra_capacidade_equipe.h"
#include "../../src/repositorio.h"
#include "../../src/servico.h"
#include "../../src/servico_usuarios.h"
#include "../../src/sessao.h"
#include "../../src/usuario.h"

namespace {
/** Imprime a classe aprovada. Entrada: nome. Saída: nenhuma. */
void ok(const char* nome) { std::cout << "  [ok] " << nome << std::endl; }
}  // namespace

void unitData() {
    Data nula;
    assert(nula.isNull() && !nula.valid());
    Data d(2026, 10, 13);
    assert(d.valid() && d.year() == 2026 && d.month() == 10 && d.day() == 13);
    assert(d.key() == 20261013 && d.toString() == "13/10/2026");
    Data copia(d);
    assert(copia == d);
    Data atribuida;
    atribuida = d;
    assert(atribuida == d);
    Data& mesma = atribuida;
    atribuida = mesma;  // auto-atribuição
    assert(atribuida == d);
    assert(Data(2026, 10, 12) < d && d <= d && Data(2026, 10, 14) != d);
    assert(!Data(2026, 2, 29).valid() && Data(2024, 2, 29).valid() && !Data(2026, 13, 1).valid());
    assert(Data(1970, 1, 1).toDays() == 0 && Data(2026, 10, 14).toDays() - d.toDays() == 1);
    assert(Data::timeToMinutes("10:15") == 615 && Data::timeToMinutes("00:00") == 0);
    assert(Data::timeToMinutes("24:00") == -1 && Data::timeToMinutes("9:15") == -1 &&
           Data::timeToMinutes("ab:cd") == -1);
    assert(Data::validTime("23:59") && !Data::validTime("23:60"));
    assert(Data::timestamp(Data(1970, 1, 2), "01:00") == 86400 + 3600);
    assert(Data::timestamp(nula, "10:00") == -1 && Data::timestamp(d, "xx") == -1);
    assert(Data::today().valid() && Data::now() > Data::timestamp(Data(2020, 1, 1), "00:00"));
    ok("Data");
}

void unitDadosUsuario() {
    DadosUsuario vazio;
    assert(vazio.name().empty() && vazio.teamId() == 0 && vazio.birth().isNull());
    DadosUsuario d("Carlos", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2);
    DadosUsuario c(d);
    assert(c.name() == "Carlos" && c.birth() == Data(1992, 7, 15) && c.bond() == "Prefeitura" &&
           c.role() == Papel::EQUIPE_CAMPO && c.teamId() == 2);
    DadosUsuario a;
    a = d;
    assert(a.name() == d.name() && a.teamId() == 2);
    ok("DadosUsuario");
}

void unitUsuario() {
    Usuario vazio;
    assert(vazio.id() == 0 && vazio.role().empty());
    Usuario u(7, DadosUsuario("Joao", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
    Usuario c(u);
    assert(c.id() == 7 && c.name() == "Joao" && c.role() == Papel::CIDADAO && c.teamId() == 0);
    Usuario a;
    a = u;
    assert(a.id() == 7 && a.details().bond() == "Comunidade");
    a = Usuario(8, DadosUsuario("Outro", Data(1990, 1, 1), "X", Papel::CIDADAO));
    assert(u.id() == 7 && u.name() == "Joao");  // cópia profunda: original intacto
    ok("Usuario (copia profunda)");
}

void unitSessao() {
    Sessao vazia;
    assert(!vazia.valid() && vazia.user().id() == 0);
    Usuario u(7, DadosUsuario("Joao", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
    Sessao s(u);
    Sessao c(s);
    assert(c.valid() && &c.user() == &u);  // cópia rasa: mesmo objeto
    Sessao a;
    a = s;
    assert(&a.user() == &u);
    ok("Sessao (copia rasa)");
}

void unitDadosOcorrencia() {
    DadosOcorrencia vazio;
    std::time_t lim = 123;
    assert(vazio.title().empty() && vazio.teamId() == 0 && !vazio.validStartTime());
    assert(!vazio.limitTime(48, lim) && lim == 123);  // inválido: saída não muda
    DadosOcorrencia d("Buraco na via", Data(2026, 10, 13), "10:15", "Rua Treze, 23", "buraco.jpg",
                      "Pavimentacao", Porte::PESADO, 2);
    DadosOcorrencia c(d);
    assert(c.title() == "Buraco na via" && c.date() == Data(2026, 10, 13) && c.startTime() == "10:15" &&
           c.validStartTime() && c.place() == "Rua Treze, 23" && c.photo() == "buraco.jpg" &&
           c.category() == "Pavimentacao" && c.weight() == Porte::PESADO && c.teamId() == 2);
    std::time_t abertura = 0, prazo = 0;
    assert(c.limitTime(0, abertura) && abertura == Data::timestamp(Data(2026, 10, 13), "10:15"));
    assert(c.limitTime(48, prazo) && prazo - abertura == 48 * 3600);
    assert(!c.limitTime(-1, prazo));
    DadosOcorrencia a;
    a = d;
    assert(a.place() == d.place());
    ok("DadosOcorrencia (limitTime)");
}

void unitOcorrencia() {
    Ocorrencia vazia;
    assert(vazia.id() == 0 && vazia.status().empty());
    DadosOcorrencia d("Buraco", Data(2026, 10, 13), "10:15", "Rua", "f.jpg", "Pavimentacao", Porte::LEVE, 2);
    Ocorrencia o(100, 7, d, SituacaoOcorrencia::CONFIRMADA);
    Ocorrencia c(o);
    assert(c.id() == 100 && c.citizenId() == 7 && c.teamId() == 2 && c.weight() == Porte::LEVE &&
           c.status() == SituacaoOcorrencia::CONFIRMADA && c.details().title() == "Buraco");
    Ocorrencia a;
    a = o;
    assert(a.id() == 100);
    ok("Ocorrencia");
}

void unitExecucaoOS() {
    ExecucaoOS vazia;
    assert(vazia.occurrenceId() == 0 && vazia.date().isNull() && vazia.recordedAt() == 0);
    ExecucaoOS e(100, SituacaoExecucao::CONCLUIDA, "r.jpg", Data(2026, 10, 14), "09:00");
    e.attach(2, 5000);
    ExecucaoOS c(e);
    assert(c.occurrenceId() == 100 && c.status() == SituacaoExecucao::CONCLUIDA &&
           c.proofPhoto() == "r.jpg" && c.date() == Data(2026, 10, 14) && c.time() == "09:00" &&
           c.teamId() == 2 && c.recordedAt() == 5000);
    ExecucaoOS a;
    a = e;
    assert(a.teamId() == 2);
    ok("ExecucaoOS (attach)");
}

void unitPendenciaSLA() {
    PendenciaSLA vazia;
    assert(vazia.id() == 0 && vazia.status() == SituacaoPendencia::ABERTA);
    PendenciaSLA p(5, 100, 2);
    PendenciaSLA c(p);
    assert(c.id() == 5 && c.occurrenceId() == 100 && c.teamId() == 2);
    c.setStatus(SituacaoPendencia::TRATADA);
    assert(c.status() == SituacaoPendencia::TRATADA && p.status() == SituacaoPendencia::ABERTA);
    PendenciaSLA a;
    a = c;
    assert(a.status() == SituacaoPendencia::TRATADA);
    ok("PendenciaSLA (setStatus)");
}

void unitAlerta() {
    Alerta vazio;
    assert(vazio.recipientId() == 0 && vazio.pendingSlaId() == 0);
    Alerta al(10, 20);
    Alerta c(al);
    assert(c.recipientId() == 10 && c.pendingSlaId() == 20);
    Alerta a;
    a = al;
    assert(a.pendingSlaId() == 20);
    ok("Alerta");
}

void unitFiltros() {
    FiltroOcorrencia fo;
    assert(fo.start().isNull() && fo.status().empty() && fo.teamId() == 0);
    FiltroOcorrencia fo2(Data(2026, 10, 1), Data(2026, 10, 31), "Confirmada", 2);
    FiltroOcorrencia foc(fo2);
    fo = fo2;
    assert(foc.end() == Data(2026, 10, 31) && fo.status() == "Confirmada" && fo.teamId() == 2);

    FiltroHistorico fh;
    assert(fh.citizenId() == 0 && fh.teamId() == 0);
    FiltroHistorico fh2(Data(2026, 10, 1), Data(2026, 10, 31), 7, 2);
    FiltroHistorico fhc(fh2);
    fh = fh2;
    assert(fhc.citizenId() == 7 && fh.teamId() == 2 && fh.start() == Data(2026, 10, 1));

    FiltroAlerta fa;
    FiltroAlerta fac(fa);
    fa = fac;
    ok("FiltroOcorrencia, FiltroHistorico, FiltroAlerta");
}

void unitColecao() {
    Colecao<int> vazia;
    assert(vazia.empty() && vazia.size() == 0);
    Colecao<int> c;
    for (int i = 0; i < 10; ++i) c.add(i * 10);
    assert(c.size() == 10 && c.at(9) == 90);
    c.set(0, 5);
    assert(c.at(0) == 5);

    Colecao<int> copia(c);  // cópia profunda
    copia.set(1, 999);
    assert(c.at(1) == 10 && copia.at(1) == 999);

    Colecao<int> atribuida;
    atribuida.add(1);
    atribuida = c;
    atribuida.set(2, 777);
    assert(atribuida.size() == 10 && c.at(2) == 20);
    Colecao<int>& mesma = atribuida;
    atribuida = mesma;  // auto-atribuição
    assert(atribuida.size() == 10);

    bool lancou = false;
    try { c.at(10); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
    lancou = false;
    try { c.set(-1, 0); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
    ok("Colecao (copia profunda)");
}

void unitIterador() {
    Colecao<std::string> c;
    c.add("a");
    c.add("b");
    Iterador<std::string> vazio;
    assert(!vazio.hasNext());
    Iterador<std::string> it = c.iterator();
    assert(it.hasNext() && it.next() == "a");
    Iterador<std::string> copia(it);  // cópia rasa: mesma coleção, mesma posição
    assert(copia.next() == "b" && !copia.hasNext());
    assert(it.next() == "b" && !it.hasNext());
    Iterador<std::string> atribuido;
    atribuido = c.iterator();
    assert(atribuido.next() == "a");
    bool lancou = false;
    try { it.next(); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
    ok("Iterador (copia rasa)");
}

void unitRepositorio() {
    Repositorio& r = Repositorio::instance();
    r.clear();
    assert(&r == &Repositorio::instance());  // singleton
    assert(r.usuarios.empty() && r.findUser(100) == 0 && !r.teamExists(2));
    assert(r.newId() == 100 && r.newId() == 101);

    Usuario admin(1, DadosUsuario("Admin", Data(1975, 1, 1), "Prefeitura", Papel::ADMINISTRADOR));
    Sessao s(admin);
    ServicoUsuarios usuarios;
    int id = usuarios.add(s);
    Usuario carlos;
    assert(usuarios.registrar(DadosUsuario("Carlos", Data(1992, 7, 15), "Prefeitura", Papel::EQUIPE_CAMPO, 2), carlos, id));
    assert(r.findUser(carlos.id()) != 0 && r.teamExists(2) && !r.teamExists(3));

    DadosOcorrencia pesada("B", Data(2026, 10, 13), "10:15", "Rua", "f.jpg", "Pavimentacao", Porte::PESADO, 2);
    r.ocorrencias.push_back(Ocorrencia(r.newId(), 7, pesada, SituacaoOcorrencia::CONFIRMADA));
    assert(r.countActiveByTeam(2) == 1 && r.countHeavyByTeamAndDate(2, Data(2026, 10, 13)) == 1);
    assert(r.countHeavyByTeamAndDate(2, Data(2026, 10, 14)) == 0);
    assert(r.hasActiveService("Rua", "Pavimentacao") && !r.hasActiveService("Rua", "Limpeza"));

    r.clear();
    assert(r.usuarios.empty() && r.ocorrencias.empty() && r.newId() == 100);
    ok("Repositorio (singleton, buscas, contagens e clear em cascata)");
}

void unitServico() {
    Usuario u(7, DadosUsuario("Joao", Data(1998, 5, 20), "Comunidade", Papel::CIDADAO));
    Sessao s(u);
    Sessao invalida;
    Servico servico;
    assert(servico.add(invalida) == 0);
    int id1 = servico.add(s);
    int id2 = servico.add(s);
    assert(id1 > 0 && id2 > id1);
    assert(servico.remove(id1) && !servico.remove(id1));
    Servico outro;
    int id3 = outro.add(s);
    assert(id3 != id2 && !outro.remove(id2));  // ids únicos entre serviços
    ok("Servico (sessoes por referencia)");
}

void unitRegraCapacidadeEquipe() {
    Repositorio& r = Repositorio::instance();
    r.clear();
    RegraCapacidadeEquipe regra(2, 1);  // limites menores para o teste
    assert(regra.maxActive() == 2 && regra.maxHeavyPerDay() == 1);
    DadosOcorrencia leve("L", Data(2026, 10, 13), "10:15", "R1", "f.jpg", "Limpeza", Porte::LEVE, 2);
    DadosOcorrencia pesada("P", Data(2026, 10, 13), "10:15", "R2", "f.jpg", "Limpeza", Porte::PESADO, 2);
    assert(regra.allows(leve) && regra.allows(pesada));
    r.ocorrencias.push_back(Ocorrencia(r.newId(), 7, pesada, SituacaoOcorrencia::CONFIRMADA));
    assert(regra.allows(leve) && !regra.allows(pesada));  // já há 1 pesado no dia
    r.ocorrencias.push_back(Ocorrencia(r.newId(), 7, leve, SituacaoOcorrencia::CONFIRMADA));
    assert(!regra.allows(leve));  // 2 ativas = limite
    RegraCapacidadeEquipe padrao;
    assert(padrao.maxActive() == 5 && padrao.maxHeavyPerDay() == 1);
    r.clear();
    ok("RegraCapacidadeEquipe");
}

void runUnitTests() {
    std::cout << "Testes unitarios" << std::endl;
    unitData();
    unitDadosUsuario();
    unitUsuario();
    unitSessao();
    unitDadosOcorrencia();
    unitOcorrencia();
    unitExecucaoOS();
    unitPendenciaSLA();
    unitAlerta();
    unitFiltros();
    unitColecao();
    unitIterador();
    unitRepositorio();
    unitServico();
    unitRegraCapacidadeEquipe();
}
