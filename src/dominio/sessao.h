#ifndef URBANFIX_SESSAO_H
#define URBANFIX_SESSAO_H

#include "usuario.h"

// Sessão de um usuário logado. Guarda apenas uma referência (const Usuario*)
// ao Usuario criado na aplicação: a cópia é RASA e não duplica nem exclui o Usuario.
class Sessao {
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

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói o Usuario, pois não é dona dele). */
    virtual ~Sessao();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: true se a sessão referencia um usuário. */
    bool valid() const;

    /** Entradas: nenhuma. Saída: usuário logado (um Usuario vazio se a sessão for inválida). */
    const Usuario& user() const;

private:
    const Usuario* usuario_;
};

#endif
