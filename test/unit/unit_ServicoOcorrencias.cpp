#undef NDEBUG
#include <cassert>

#include "unit_ServicoOcorrencias.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/i_repositorio.h"
#include "../../src/regra_capacidade_equipe.h"
#include "../../src/servico_ocorrencias.h"

namespace {
/** Regra de teste de outra prefeitura: só aceita três categorias. */
class RegraCategorias : public Regra<DadosOcorrencia> {
public:
    virtual bool allows(const DadosOcorrencia& d) const {
        return d.category() == "Pavimentacao" || d.category() == "Iluminacao" || d.category() == "Limpeza";
    }
};
}  // namespace

void unit_ServicoOcorrencias_constructor(void) {
    CenarioTeste c;
    ServicoOcorrencias s;  // sem sessões e sem regras
    assert(s.query(FiltroOcorrencia(), 1).empty());
    int id = s.add(c.sJoao);
    Ocorrencia o;
    assert(id > 0 && s.registrar(dadosOcorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), o, id));
}

void unit_ServicoOcorrencias_destructor(void) {
    RegraCapacidadeEquipe regra;
    IServicoOcorrencias* s = new ServicoOcorrencias();
    s->add(regra);
    delete s;  // não destrói a regra
    assert(regra.maxActive() == 5);
}

void unit_ServicoOcorrencias_add(void) {
    CenarioTeste c;
    ServicoOcorrencias s;
    RegraCategorias categorias;
    s.add(categorias);         // add(Regra)
    int id = s.add(c.sJoao);  // add(Sessao), herdado de Servico
    Ocorrencia o;
    assert(!s.registrar(dadosOcorrencia("Praca Tiradentes", Data(2026, 10, 20), Porte::LEVE, 2, "Jardinagem"), o, id));
    assert(s.registrar(dadosOcorrencia("Praca Tiradentes", Data(2026, 10, 20), Porte::LEVE, 2, "Limpeza"), o, id));
}

void unit_ServicoOcorrencias_registrar(void) {
    CenarioTeste c;
    ServicoOcorrencias s;
    RegraCapacidadeEquipe capacidade;
    s.add(capacidade);
    int idJoao = s.add(c.sJoao);

    // CT-01: "Buraco na via", Pesado, equipe 2 -> Confirmada e exclusiva da equipe 2
    Ocorrencia o;
    assert(s.registrar(DadosOcorrencia("Buraco na via", Data(2026, 10, 13), "10:15",
                                       "Rua Treze, 23 (-20.3982, -43.5137)", "buraco.jpg",
                                       "Pavimentacao", Porte::PESADO, 2), o, idJoao));
    assert(o.id() > 0 && o.status() == SituacaoOcorrencia::CONFIRMADA && o.teamId() == 2);
    assert(o.citizenId() == c.joao.id() && repositorio().findOccurrence(o.id()) != 0);

    // CT-02: segundo Pesado da equipe 2 no mesmo dia -> recusado (RegraCapacidadeEquipe)
    Ocorrencia recusada;
    assert(!s.registrar(DadosOcorrencia("Afundamento de bueiro", Data(2026, 10, 13), "14:00", "Av. JK, 105",
                                        "bueiro.jpg", "Pavimentacao", Porte::PESADO, 2), recusada, idJoao));
    assert(recusada.id() == 0 && repositorio().countHeavyByTeamAndDate(2, Data(2026, 10, 13)) == 1);

    // validações do núcleo
    Data d(2026, 10, 14);
    assert(!s.registrar(dadosOcorrencia("Rua X", d, Porte::LEVE, 2, "Limpeza", ""), recusada, idJoao));        // sem foto
    assert(!s.registrar(dadosOcorrencia("Rua X", d, Porte::LEVE, 2, "Limpeza", "f.jpg", "25:00"), recusada, idJoao));
    assert(!s.registrar(dadosOcorrencia("", d, Porte::LEVE, 2), recusada, idJoao));                             // sem endereço
    assert(!s.registrar(dadosOcorrencia("Rua X", Data(2026, 2, 30), Porte::LEVE, 2), recusada, idJoao));        // data inválida
    assert(!s.registrar(dadosOcorrencia("Rua X", d, "Medio", 2), recusada, idJoao));                            // porte
    assert(!s.registrar(dadosOcorrencia("Rua X", d, Porte::LEVE, 9), recusada, idJoao));                        // equipe inexistente
    assert(!s.registrar(dadosOcorrencia("Rua Treze, 23 (-20.3982, -43.5137)", d, Porte::LEVE, 3), recusada, idJoao));  // exclusividade

    // só Cidadão registra
    int idCarlos = s.add(c.sCarlos);
    assert(!s.registrar(dadosOcorrencia("Rua Y", d, Porte::LEVE, 2), recusada, idCarlos));
    assert(recusada.id() == 0 && repositorio().occurrences().size() == 1);
}

void unit_ServicoOcorrencias_query(void) {
    CenarioTeste c;
    ServicoOcorrencias s;
    int idJoao = s.add(c.sJoao), idMaria = s.add(c.sMaria);
    Ocorrencia a, b, x;
    assert(s.registrar(dadosOcorrencia("Rua Treze, 23", Data(2026, 10, 13), Porte::PESADO, 2), a, idJoao));
    assert(s.registrar(dadosOcorrencia("Rua Direita, 99", Data(2026, 10, 15), Porte::LEVE, 3, "Iluminacao"), b, idMaria));
    assert(s.registrar(dadosOcorrencia("Rua Nova, 7", Data(2026, 11, 5), Porte::LEVE, 2, "Limpeza"), x, idJoao));

    // CT-01: Carlos (equipe 2) filtra outubro + Confirmada e percorre com o iterador
    int idCarlos = s.add(c.sCarlos);
    Colecao<Ocorrencia> fila = s.query(FiltroOcorrencia(Data(2026, 10, 1), Data(2026, 10, 31),
                                                        SituacaoOcorrencia::CONFIRMADA), idCarlos);
    assert(fila.size() == 1);
    Iterador<Ocorrencia> it = fila.iterator();
    assert(it.next().id() == a.id() && !it.hasNext());

    // CT-02: equipe 2 pedindo a equipe 3 -> vazia, sem mostrar a ocorrência da outra equipe
    assert(s.query(FiltroOcorrencia(Data(), Data(), "", 3), idCarlos).empty());
    assert(s.query(FiltroOcorrencia(Data(2026, 12, 1), Data(2026, 12, 31)), idCarlos).empty());

    // escopo por papel
    assert(s.query(FiltroOcorrencia(), idJoao).size() == 2);   // Cidadão: as próprias
    assert(s.query(FiltroOcorrencia(), idMaria).size() == 1);
    int idMarina = s.add(c.sMarina);
    assert(s.query(FiltroOcorrencia(), idMarina).size() == 3);  // Gestor: todas
    assert(s.query(FiltroOcorrencia(Data(), Data(), "", 3), idMarina).size() == 1);
    int idAdmin = s.add(c.sAdmin);
    assert(s.query(FiltroOcorrencia(), idAdmin).size() == 3);   // Administrador: todas
    int idSistema = s.add(c.sSistema);
    assert(s.query(FiltroOcorrencia(), idSistema).empty());     // Sistema: nenhum escopo
    assert(s.query(FiltroOcorrencia(), 999999).empty());        // sessão inexistente
}

void run_unit_tests_ServicoOcorrencias(void) {
    unit_ServicoOcorrencias_constructor();
    unit_ServicoOcorrencias_destructor();
    unit_ServicoOcorrencias_add();
    unit_ServicoOcorrencias_registrar();
    unit_ServicoOcorrencias_query();
    aprovado("ServicoOcorrencias", 5);
}
