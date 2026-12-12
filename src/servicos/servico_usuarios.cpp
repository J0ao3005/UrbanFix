#include "servico_usuarios.h"

#include "constantes.h"
#include "i_repositorio.h"
#include "utilitarios.h"

// ------------------------------------------------------------------ corpo (ServicoUsuariosBody)

// Construtor padrão.
ServicoUsuariosBody::ServicoUsuariosBody() : ServicoBody(), regras_() {}

// Destrutor: as regras pertencem à aplicação.
ServicoUsuariosBody::~ServicoUsuariosBody() {}

// Guarda a referência à regra.
void ServicoUsuariosBody::add(const Regra<DadosUsuario>& regra) { regras_.push_back(&regra); }

// Cadastra o usuário depois de todas as validações.
bool ServicoUsuariosBody::registrar(const DadosUsuario& dados, Usuario& usuario, int idSessao) {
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

// ------------------------------------------------------------------ handle (ServicoUsuarios)

// Construtor padrão: troca o corpo de Servico pelo ServicoUsuariosBody.
ServicoUsuarios::ServicoUsuarios() : IServico(), IServicoUsuarios(), Servico() {
    trocarCorpo(pImpl_, new ServicoUsuariosBody());
}

// Destrutor: o Handle<ServicoBody> solta a referência (as regras pertencem à aplicação).
ServicoUsuarios::~ServicoUsuarios() {}

// O corpo criado no construtor é sempre um ServicoUsuariosBody.
ServicoUsuariosBody* ServicoUsuarios::corpo() const {
    return static_cast<ServicoUsuariosBody*>(pImpl_);
}

void ServicoUsuarios::add(const Regra<DadosUsuario>& regra) { corpo()->add(regra); }

bool ServicoUsuarios::registrar(const DadosUsuario& dados, Usuario& usuario, int idSessao) {
    return corpo()->registrar(dados, usuario, idSessao);
}
