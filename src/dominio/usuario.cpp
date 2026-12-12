#include "usuario.h"

// ------------------------------------------------------------------ corpo (UsuarioBody)

// Construtor com id e dados (os dados são copiados). Padrão: usuário vazio.
UsuarioBody::UsuarioBody(int id, const DadosUsuario& dados) : id_(id), dados_(dados) {}

// Destrutor: DadosUsuario é destruído automaticamente (composição).
UsuarioBody::~UsuarioBody() {}

int UsuarioBody::id() const { return id_; }
const DadosUsuario& UsuarioBody::details() const { return dados_; }
std::string UsuarioBody::name() const { return dados_.name(); }
std::string UsuarioBody::role() const { return dados_.role(); }
int UsuarioBody::teamId() const { return dados_.teamId(); }

// ------------------------------------------------------------------ handle (Usuario)

// Construtor padrão: o Handle<UsuarioBody> cria o corpo padrão (usuário vazio).
Usuario::Usuario() : Handle<UsuarioBody>() {}

// Construtor com id e dados: troca o corpo padrão pelo corpo com os valores.
Usuario::Usuario(int id, const DadosUsuario& dados) : Handle<UsuarioBody>() {
    trocarCorpo(pImpl_, new UsuarioBody(id, dados));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
Usuario::Usuario(const Usuario& outro) : Handle<UsuarioBody>(outro) {}

// Atribuição: o Handle<UsuarioBody> cuida da contagem de referências e da auto-atribuição.
Usuario& Usuario::operator=(const Usuario& outro) {
    Handle<UsuarioBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<UsuarioBody> solta a referência.
Usuario::~Usuario() {}

int Usuario::id() const { return pImpl_->id(); }
const DadosUsuario& Usuario::details() const { return pImpl_->details(); }
std::string Usuario::name() const { return pImpl_->name(); }
std::string Usuario::role() const { return pImpl_->role(); }
int Usuario::teamId() const { return pImpl_->teamId(); }
