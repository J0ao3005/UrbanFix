#include "servico.h"

int Servico::proximoIdSessao_ = 1;

// Construtor padrão: nenhuma sessão.
Servico::Servico() : IServico(), sessoes_() {}

// Destrutor: só esquece os ponteiros; as Sessoes pertencem à aplicação.
Servico::~Servico() {}

// Guarda a referência à sessão e devolve um id único.
int Servico::add(const Sessao& sessao) {
    if (!sessao.valid()) return 0;
    int id = proximoIdSessao_++;
    sessoes_[id] = &sessao;
    return id;
}

// Remove a sessão deste serviço.
bool Servico::remove(int idSessao) { return sessoes_.erase(idSessao) > 0; }

// Procura a sessão pelo id.
const Sessao* Servico::session(int idSessao) const {
    std::map<int, const Sessao*>::const_iterator it = sessoes_.find(idSessao);
    return it == sessoes_.end() ? 0 : it->second;
}

// Usuário da sessão, ou 0.
const Usuario* Servico::user(int idSessao) const {
    const Sessao* s = session(idSessao);
    return s ? &s->user() : 0;
}
