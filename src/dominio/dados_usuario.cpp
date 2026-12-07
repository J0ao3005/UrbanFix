#include "dados_usuario.h"

// Construtor padrão: dados vazios.
DadosUsuario::DadosUsuario() : nome_(), vinculo_(), papel_(), nascimento_(), idEquipe_(0) {}

// Construtor com os dados do cadastro.
DadosUsuario::DadosUsuario(const std::string& nome, const Data& dataNascimento,
                           const std::string& vinculo, const std::string& papel, int idEquipe)
    : nome_(nome), vinculo_(vinculo), papel_(papel), nascimento_(dataNascimento), idEquipe_(idEquipe) {}

// Construtor de cópia (profunda).
DadosUsuario::DadosUsuario(const DadosUsuario& outro)
    : nome_(outro.nome_), vinculo_(outro.vinculo_), papel_(outro.papel_),
      nascimento_(outro.nascimento_), idEquipe_(outro.idEquipe_) {}

// Atribuição com proteção contra auto-atribuição.
DadosUsuario& DadosUsuario::operator=(const DadosUsuario& outro) {
    if (this != &outro) {
        nome_ = outro.nome_;
        vinculo_ = outro.vinculo_;
        papel_ = outro.papel_;
        nascimento_ = outro.nascimento_;
        idEquipe_ = outro.idEquipe_;
    }
    return *this;
}

// Destrutor: nada a liberar.
DadosUsuario::~DadosUsuario() {}

std::string DadosUsuario::name() const { return nome_; }
Data DadosUsuario::birth() const { return nascimento_; }
std::string DadosUsuario::bond() const { return vinculo_; }
std::string DadosUsuario::role() const { return papel_; }
int DadosUsuario::teamId() const { return idEquipe_; }
