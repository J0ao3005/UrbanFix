#ifndef URBANFIX_SESSAO_H
#define URBANFIX_SESSAO_H

#include "handle_body.h"
#include "handle_body_apoio.h"
#include "usuario.h"

// CORPO (Body) de Sessao: guarda o ponteiro para o Usuario logado. Lado "implementação"
// do idioma Handle-Body; o cliente usa a classe Sessao (o handle), que delega a este corpo.
class SessaoBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Entrada: usuário (ou 0). Saída: corpo que o referencia. */
    explicit SessaoBody(const Usuario* usuario = 0);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói o Usuario, pois não é dono dele). */
    virtual ~SessaoBody();

    bool valid() const;
    const Usuario& user() const;

private:
    SessaoBody(const SessaoBody&);             // cópia proibida (o handle compartilha o corpo)
    SessaoBody& operator=(const SessaoBody&);  // atribuição proibida

    const Usuario* usuario_;
};

// Sessão de um usuário logado. Guarda apenas uma referência (const Usuario*)
// ao Usuario criado na aplicação: a cópia é RASA e não duplica nem exclui o Usuario.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo SessaoBody.
class Sessao : public Handle<SessaoBody> {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: sessão vazia (inválida). */
    Sessao();

    /**
     * Construtor com usuário.
     * Entrada: usuário logado (precisa continuar existindo enquanto a sessão for usada).
     * Saída: sessão que referencia esse usuário.
     */
    explicit Sessao(const Usuario& usuario);

    /** Construtor de cópia (rasa). Entrada: outra sessão. Saída: sessão que aponta para o mesmo Usuario. */
    Sessao(const Sessao& outra);

    /** Atribuição (rasa). Entrada: outra sessão. Saída: referência a esta sessão, apontando para o mesmo Usuario. */
    Sessao& operator=(const Sessao& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói o Usuario, pois não é dona dele; libera o corpo na última referência). */
    virtual ~Sessao();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: true se a sessão referencia um usuário. */
    bool valid() const;

    /** Entradas: nenhuma. Saída: usuário logado (um Usuario vazio se a sessão for inválida). */
    const Usuario& user() const;
};

#endif
