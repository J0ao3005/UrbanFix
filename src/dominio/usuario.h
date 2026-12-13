#ifndef URBANFIX_USUARIO_H
#define URBANFIX_USUARIO_H

#include <string>

#include "dados_usuario.h"
#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de Usuario: guarda o id e os dados cadastrais. Lado "implementação" do
// idioma Handle-Body; o cliente usa a classe Usuario (o handle), que delega a este corpo.
class UsuarioBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Saída: usuário vazio (id 0). */
    UsuarioBody(int id = 0, const DadosUsuario& dados = DadosUsuario());
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (os dados são destruídos junto). */
    virtual ~UsuarioBody();

    int id() const;
    const DadosUsuario& details() const;
    std::string name() const;
    std::string role() const;
    int teamId() const;

private:
    UsuarioBody(const UsuarioBody&);             // cópia proibida (o handle compartilha o corpo)
    UsuarioBody& operator=(const UsuarioBody&);  // atribuição proibida

    int id_;
    DadosUsuario dados_;
};

// Usuário do sistema. Compõe DadosUsuario por valor.
// O id é gerado pelo ServicoUsuarios no cadastro; Administrador e Sistema
// são criados diretamente na carga inicial.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo UsuarioBody.
class Usuario : public Handle<UsuarioBody> {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: usuário vazio (id 0). */
    Usuario();

    /**
     * Construtor com valores.
     * Entradas: id do usuário e seus dados (copiados por valor).
     * Saída: usuário com esse id e esses dados.
     */
    Usuario(int id, const DadosUsuario& dados);

    /** Construtor de cópia. Entrada: outro usuário. Saída: usuário que compartilha o corpo do outro (valor imutável, equivale a uma cópia independente). */
    Usuario(const Usuario& outro);

    /** Atribuição. Entrada: outro usuário. Saída: referência a este usuário, igual ao outro. */
    Usuario& operator=(const Usuario& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~Usuario();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: id do usuário. */
    int id() const;
    /** Entradas: nenhuma. Saída: referência constante aos dados cadastrais. */
    const DadosUsuario& details() const;
    /** Entradas: nenhuma. Saída: nome (atalho para details().name()). */
    std::string name() const;
    /** Entradas: nenhuma. Saída: papel (Cidadao, Equipe de Campo, Gestor Publico, Administrador ou Sistema). */
    std::string role() const;
    /** Entradas: nenhuma. Saída: id da equipe (0 para Cidadão, Administrador e Sistema). */
    int teamId() const;
};

#endif
