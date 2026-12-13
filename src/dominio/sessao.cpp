#include "sessao.h"

// ------------------------------------------------------------------ corpo (SessaoBody)

// Construtor: guarda o endereço do usuário (referência, sem cópia). Padrão: sem usuário.
SessaoBody::SessaoBody(const Usuario* usuario) : usuario_(usuario) {}

// Destrutor: não destrói o Usuario.
SessaoBody::~SessaoBody() {}

bool SessaoBody::valid() const { return usuario_ != 0; }

// Devolve o usuário referenciado ou um usuário vazio.
const Usuario& SessaoBody::user() const {
    static const Usuario vazio;
    return usuario_ ? *usuario_ : vazio;
}

// ------------------------------------------------------------------ handle (Sessao)

// Construtor padrão: o Handle<SessaoBody> cria o corpo padrão (sessão sem usuário).
Sessao::Sessao() : Handle<SessaoBody>() {}

// Construtor com usuário: troca o corpo padrão pelo corpo que referencia o usuário.
Sessao::Sessao(const Usuario& usuario) : Handle<SessaoBody>() {
    trocarCorpo(pImpl_, new SessaoBody(&usuario));
}

// Construtor de cópia rasa: compartilha o corpo, que aponta para o mesmo Usuario.
Sessao::Sessao(const Sessao& outra) : Handle<SessaoBody>(outra) {}

// Atribuição rasa: o Handle<SessaoBody> cuida da contagem de referências e da auto-atribuição.
Sessao& Sessao::operator=(const Sessao& outra) {
    Handle<SessaoBody>::operator=(outra);
    return *this;
}

// Destrutor: o Handle<SessaoBody> solta a referência; o Usuario não é destruído.
Sessao::~Sessao() {}

bool Sessao::valid() const { return pImpl_->valid(); }
const Usuario& Sessao::user() const { return pImpl_->user(); }
