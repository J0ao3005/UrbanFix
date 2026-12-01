#include "servico_usuarios.h"

#include "constantes.h"
#include "repositorio.h"

// Construtor padrão.
ServicoUsuarios::ServicoUsuarios() : Servico(), regras_() {}

// Destrutor: as regras pertencem à aplicação.
ServicoUsuarios::~ServicoUsuarios() {}

// Guarda a referência à regra.
void ServicoUsuarios::add(const Regra<DadosUsuario>& regra) { regras_.push_back(&regra); }

// Cadastra o usuário depois de todas as validações.
bool ServicoUsuarios::registrar(const DadosUsuario& dados, Usuario& usuario, int idSessao) {
    // 1) sessão de Administrador
    const Usuario* solicitante = user(idSessao);
    if (!solicitante || solicitante->role() != Papel::ADMINISTRADOR) return false;

    // 2) campos obrigatórios
    if (dados.name().empty() || dados.bond().empty()) return false;
    if (!dados.birth().valid() || Data::today() < dados.birth()) return false;

    // 3) papel permitido
    const std::string papel = dados.role();
    bool temEquipe = (papel == Papel::EQUIPE_CAMPO || papel == Papel::GESTOR);
    if (!temEquipe && papel != Papel::CIDADAO) return false;

    // 4) vínculo de equipe
    if (temEquipe && dados.teamId() <= 0) return false;
    if (!temEquipe && dados.teamId() != 0) return false;

    // 5) duplicidade (nome + data de nascimento)
    Repositorio& repo = Repositorio::instance();
    for (size_t i = 0; i < repo.usuarios.size(); ++i)
        if (repo.usuarios[i].name() == dados.name() && repo.usuarios[i].details().birth() == dados.birth())
            return false;

    // 6) regras do cliente
    for (size_t i = 0; i < regras_.size(); ++i)
        if (!regras_[i]->allows(dados)) return false;

    // grava e devolve o usuário criado
    Usuario novo(repo.newId(), dados);
    repo.usuarios.push_back(novo);
    usuario = novo;
    return true;
}
