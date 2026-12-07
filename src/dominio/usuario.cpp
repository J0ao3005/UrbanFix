#include "usuario.h"

// Construtor padrão: usuário vazio.
Usuario::Usuario() : id_(0), dados_() {}

// Construtor com id e dados (os dados são copiados).
Usuario::Usuario(int id, const DadosUsuario& dados) : id_(id), dados_(dados) {}

// Construtor de cópia (profunda).
Usuario::Usuario(const Usuario& outro) : id_(outro.id_), dados_(outro.dados_) {}

// Atribuição com proteção contra auto-atribuição.
Usuario& Usuario::operator=(const Usuario& outro) {
    if (this != &outro) {
        id_ = outro.id_;
        dados_ = outro.dados_;
    }
    return *this;
}

// Destrutor: DadosUsuario é destruído automaticamente (composição).
Usuario::~Usuario() {}

int Usuario::id() const { return id_; }
const DadosUsuario& Usuario::details() const { return dados_; }
std::string Usuario::name() const { return dados_.name(); }
std::string Usuario::role() const { return dados_.role(); }
int Usuario::teamId() const { return dados_.teamId(); }
