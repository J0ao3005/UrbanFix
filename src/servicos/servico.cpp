#include "servico.h"

int ServicoBody::proximoIdSessao_ = 1;

// ------------------------------------------------------------------ corpo (ServicoBody)

// Construtor padrão: nenhuma sessão.
ServicoBody::ServicoBody() : sessoes_() {}

// Destrutor: só esquece os ponteiros; as Sessoes pertencem à aplicação.
ServicoBody::~ServicoBody() {}

// Guarda a referência à sessão e devolve um id único.
int ServicoBody::add(const Sessao& sessao) {
    if (!sessao.valid()) return 0;
    int id = proximoIdSessao_++;
    sessoes_[id] = &sessao;
    return id;
}

// Remove a sessão deste serviço.
bool ServicoBody::remove(int idSessao) { return sessoes_.erase(idSessao) > 0; }

// Procura a sessão pelo id.
const Sessao* ServicoBody::session(int idSessao) const {
    std::map<int, const Sessao*>::const_iterator it = sessoes_.find(idSessao);
    return it == sessoes_.end() ? 0 : it->second;
}

// Usuário da sessão, ou 0.
const Usuario* ServicoBody::user(int idSessao) const {
    const Sessao* s = session(idSessao);
    return s ? &s->user() : 0;
}

// ------------------------------------------------------------------ handle (Servico)

// Construtor padrão: o Handle<ServicoBody> cria o corpo padrão (sem sessões).
Servico::Servico() : IServico(), Handle<ServicoBody>() {}

// Destrutor: o Handle<ServicoBody> solta a referência (o corpo some junto).
Servico::~Servico() {}

int Servico::add(const Sessao& sessao) { return pImpl_->add(sessao); }

bool Servico::remove(int idSessao) { return pImpl_->remove(idSessao); }

const Sessao* Servico::session(int idSessao) const { return pImpl_->session(idSessao); }

const Usuario* Servico::user(int idSessao) const { return pImpl_->user(idSessao); }
