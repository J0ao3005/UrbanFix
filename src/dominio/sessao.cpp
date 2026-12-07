#include "sessao.h"

// Construtor padrão: sessão sem usuário.
Sessao::Sessao() : usuario_(0) {}

// Construtor: guarda o endereço do usuário (referência, sem cópia).
Sessao::Sessao(const Usuario& usuario) : usuario_(&usuario) {}

// Construtor de cópia rasa: copia só o ponteiro.
Sessao::Sessao(const Sessao& outra) : usuario_(outra.usuario_) {}

// Atribuição rasa com proteção contra auto-atribuição.
Sessao& Sessao::operator=(const Sessao& outra) {
    if (this != &outra) usuario_ = outra.usuario_;
    return *this;
}

// Destrutor: não destrói o Usuario.
Sessao::~Sessao() {}

bool Sessao::valid() const { return usuario_ != 0; }

// Devolve o usuário referenciado ou um usuário vazio.
const Usuario& Sessao::user() const {
    static const Usuario vazio;
    return usuario_ ? *usuario_ : vazio;
}
