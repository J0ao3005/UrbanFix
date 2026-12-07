#ifndef URBANFIX_SERVICO_H
#define URBANFIX_SERVICO_H

#include <map>

#include "i_servico.h"
#include "sessao.h"

// CLASSE CONCRETA da interface IServico e superclasse das implementações dos
// serviços. Guarda as sessões abertas por referência (map<int, const Sessao*>:
// agregação, não exclui a Sessao). A aplicação passa o idSessao em cada operação e
// o serviço descobre quem está pedindo. Os ids são únicos entre todos os serviços.
// Cópia proibida.
class Servico : public virtual IServico {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: serviço sem sessões. */
    Servico();

    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma (não destrói as Sessoes). */
    virtual ~Servico();

    /**
     * Abre uma sessão neste serviço.
     * Entrada: sessão do usuário (deve continuar existindo enquanto estiver aberta;
     *          não passe um objeto temporário).
     * Saída: idSessao (> 0) a usar nas operações, ou 0 se a sessão for inválida.
     */
    virtual int add(const Sessao& sessao);

    /**
     * Encerra uma sessão só neste serviço.
     * Entrada: idSessao devolvido por add().
     * Saída: true se a sessão existia e foi removida; false caso contrário.
     */
    virtual bool remove(int idSessao);

protected:
    /** Entrada: idSessao. Saída: ponteiro para a sessão, ou 0 se não existir neste serviço. */
    const Sessao* session(int idSessao) const;

    /** Entrada: idSessao. Saída: ponteiro para o usuário da sessão, ou 0 se não existir. */
    const Usuario* user(int idSessao) const;

private:
    Servico(const Servico&);             // cópia proibida
    Servico& operator=(const Servico&);  // atribuição proibida

    static int proximoIdSessao_;
    std::map<int, const Sessao*> sessoes_;
};

#endif
