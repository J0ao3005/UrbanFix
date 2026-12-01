#include "servico_ocorrencias.h"

#include "constantes.h"
#include "repositorio.h"

// Construtor padrão.
ServicoOcorrencias::ServicoOcorrencias()
    : Servico(), Consulta<Ocorrencia, FiltroOcorrencia>(), regras_() {}

// Destrutor: as regras pertencem à aplicação.
ServicoOcorrencias::~ServicoOcorrencias() {}

// Guarda a referência à regra.
void ServicoOcorrencias::add(const Regra<DadosOcorrencia>& r) { regras_.push_back(&r); }

// Registra a ocorrência depois de todas as validações.
bool ServicoOcorrencias::registrar(const DadosOcorrencia& dados, Ocorrencia& ocorrencia,
                                   int idSessao) {
    Repositorio& repo = Repositorio::instance();

    // 1) sessão de Cidadão cadastrado
    const Usuario* cidadao = user(idSessao);
    if (!cidadao || cidadao->role() != Papel::CIDADAO || !repo.findUser(cidadao->id())) return false;

    // 2) campos obrigatórios (foto e horário válidos)
    if (dados.title().empty() || dados.place().empty() || dados.photo().empty() ||
        dados.category().empty())
        return false;
    if (!dados.date().valid() || !dados.validStartTime()) return false;

    // 3) porte e equipe
    if (dados.weight() != Porte::LEVE && dados.weight() != Porte::PESADO) return false;
    if (!repo.teamExists(dados.teamId())) return false;

    // 4) exclusividade: o mesmo serviço não pode estar ativo em duas filas
    if (repo.hasActiveService(dados.place(), dados.category())) return false;

    // 5) regras do cliente (capacidade da equipe etc.)
    for (size_t i = 0; i < regras_.size(); ++i)
        if (!regras_[i]->allows(dados)) return false;

    // grava na fila exclusiva da equipe
    Ocorrencia nova(repo.newId(), cidadao->id(), dados, SituacaoOcorrencia::CONFIRMADA);
    repo.ocorrencias.push_back(nova);
    ocorrencia = nova;
    return true;
}

// Consulta respeitando o escopo do papel.
Colecao<Ocorrencia> ServicoOcorrencias::query(const FiltroOcorrencia& f, int idSessao) {
    Colecao<Ocorrencia> resultado;
    const Usuario* u = user(idSessao);
    if (!u) return resultado;

    const std::string papel = u->role();
    bool cidadao = papel == Papel::CIDADAO;
    bool equipe = papel == Papel::EQUIPE_CAMPO;
    bool todos = papel == Papel::GESTOR || papel == Papel::ADMINISTRADOR;
    if (!cidadao && !equipe && !todos) return resultado;
    if (equipe && f.teamId() != 0 && f.teamId() != u->teamId()) return resultado;  // outra equipe

    const std::vector<Ocorrencia>& lista = Repositorio::instance().ocorrencias;
    for (size_t i = 0; i < lista.size(); ++i) {
        const Ocorrencia& oc = lista[i];
        if (cidadao && oc.citizenId() != u->id()) continue;
        if (equipe && oc.teamId() != u->teamId()) continue;
        if (f.teamId() != 0 && oc.teamId() != f.teamId()) continue;
        if (!f.status().empty() && oc.status() != f.status()) continue;
        Data d = oc.details().date();
        if (!f.start().isNull() && d < f.start()) continue;
        if (!f.end().isNull() && f.end() < d) continue;
        resultado.add(oc);
    }
    return resultado;
}
