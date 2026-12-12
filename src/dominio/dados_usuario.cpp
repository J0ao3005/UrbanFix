#include "dados_usuario.h"

// ------------------------------------------------------------------ corpo (DadosUsuarioBody)

// Construtor com os dados do cadastro (padrão: dados vazios).
DadosUsuarioBody::DadosUsuarioBody(const std::string& nome, const Data& dataNascimento,
                                   const std::string& vinculo, const std::string& papel,
                                   int idEquipe)
    : nome_(nome), vinculo_(vinculo), papel_(papel), nascimento_(dataNascimento), idEquipe_(idEquipe) {}

// Destrutor: nada a liberar.
DadosUsuarioBody::~DadosUsuarioBody() {}

std::string DadosUsuarioBody::name() const { return nome_; }
Data DadosUsuarioBody::birth() const { return nascimento_; }
std::string DadosUsuarioBody::bond() const { return vinculo_; }
std::string DadosUsuarioBody::role() const { return papel_; }
int DadosUsuarioBody::teamId() const { return idEquipe_; }

// ------------------------------------------------------------------ handle (DadosUsuario)

// Construtor padrão: o Handle<DadosUsuarioBody> cria o corpo padrão (dados vazios).
DadosUsuario::DadosUsuario() : Handle<DadosUsuarioBody>() {}

// Construtor com os dados do cadastro: troca o corpo padrão pelo corpo com os valores.
DadosUsuario::DadosUsuario(const std::string& nome, const Data& dataNascimento,
                           const std::string& vinculo, const std::string& papel, int idEquipe)
    : Handle<DadosUsuarioBody>() {
    trocarCorpo(pImpl_, new DadosUsuarioBody(nome, dataNascimento, vinculo, papel, idEquipe));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
DadosUsuario::DadosUsuario(const DadosUsuario& outro) : Handle<DadosUsuarioBody>(outro) {}

// Atribuição: o Handle<DadosUsuarioBody> cuida da contagem de referências e da auto-atribuição.
DadosUsuario& DadosUsuario::operator=(const DadosUsuario& outro) {
    Handle<DadosUsuarioBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<DadosUsuarioBody> solta a referência.
DadosUsuario::~DadosUsuario() {}

std::string DadosUsuario::name() const { return pImpl_->name(); }
Data DadosUsuario::birth() const { return pImpl_->birth(); }
std::string DadosUsuario::bond() const { return pImpl_->bond(); }
std::string DadosUsuario::role() const { return pImpl_->role(); }
int DadosUsuario::teamId() const { return pImpl_->teamId(); }
