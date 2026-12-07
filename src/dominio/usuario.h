#ifndef URBANFIX_USUARIO_H
#define URBANFIX_USUARIO_H

#include <string>

#include "dados_usuario.h"

// Usuário do sistema (cópia profunda). Compõe DadosUsuario por valor.
// O id é gerado pelo ServicoUsuarios no cadastro; Administrador e Sistema
// são criados diretamente na carga inicial.
class Usuario {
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

    /** Construtor de cópia. Entrada: outro usuário. Saída: cópia independente. */
    Usuario(const Usuario& outro);

    /** Atribuição. Entrada: outro usuário. Saída: referência a este usuário, igual ao outro. */
    Usuario& operator=(const Usuario& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (os dados são destruídos junto). */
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

private:
    int id_;
    DadosUsuario dados_;
};

#endif
