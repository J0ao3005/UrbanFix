#ifndef URBANFIX_CONSULTA_H
#define URBANFIX_CONSULTA_H

#include "colecao.h"

// Interface única das consultas: o tipo do filtro F escolhe qual consulta roda.
// Classe abstrata: só existe por referência; cópia proibida.
template <class T, class F>
class Consulta {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: consulta (usado pelos serviços). */
    Consulta() {}

    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~Consulta() {}

    /**
     * Executa a consulta.
     * Entradas:
     *   filtro   - critérios da busca (tipo F)
     *   idSessao - sessão de quem pede; define o escopo de acesso do papel
     * Saída: Colecao<T> com os resultados (vazia se não houver resultado ou se o acesso for negado).
     */
    virtual Colecao<T> query(const F& filtro, int idSessao) = 0;

private:
    Consulta(const Consulta&);             // cópia proibida
    Consulta& operator=(const Consulta&);  // atribuição proibida
};

#endif
