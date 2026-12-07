#include "servico_usuarios.h"

#include "constantes.h"
#include "i_repositorio.h"
#include "utilitarios.h"

// Construtor padrão.
ServicoUsuarios::ServicoUsuarios() : IServico(), IServicoUsuarios(), Servico(), regras_() {}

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
    if (!papelCadastravel(dados.role())) return false;

    // 4) vínculo de equipe
    bool temEquipe = papelComEquipe(dados.role());
    if (temEquipe && dados.teamId() <= 0) return false;
    if (!temEquipe && dados.teamId() != 0) return false;

    // 5) duplicidade (nome + data de nascimento)
    IRepositorio& repo = repositorio();
    const std::vector<Usuario>& cadastrados = repo.users();
    for (size_t i = 0; i < cadastrados.size(); ++i)
        if (cadastrados[i].name() == dados.name() && cadastrados[i].details().birth() == dados.birth())
            return false;

    // 6) regras do cliente
    for (size_t i = 0; i < regras_.size(); ++i)
        if (!regras_[i]->allows(dados)) return false;

    // grava e devolve o usuário criado
    Usuario novo(repo.newId(), dados);
    repo.addUser(novo);
    usuario = novo;
    return true;
}
