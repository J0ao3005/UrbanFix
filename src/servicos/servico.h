#ifndef URBANFIX_SERVICO_H
#define URBANFIX_SERVICO_H

#include <map>

#include "handle_body.h"
#include "handle_body_apoio.h"
#include "i_servico.h"
#include "sessao.h"

// CORPO (Body) de Servico e superclasse dos corpos dos serviços. Guarda as sessões abertas
// por referência (map<int, const Sessao*>: agregação, não exclui a Sessao). Lado
// "implementação" do idioma Handle-Body; os serviços (handles) delegam a estes corpos.
// Os ids de sessão são únicos entre todos os serviços.
class ServicoBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle). Entradas: nenhuma. Saída: corpo sem sessões. */
    ServicoBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói as Sessoes). */
    virtual ~ServicoBody();

    int add(const Sessao& sessao);
    bool remove(int idSessao);
    const Sessao* session(int idSessao) const;
    const Usuario* user(int idSessao) const;

private:
    ServicoBody(const ServicoBody&);             // cópia proibida
    ServicoBody& operator=(const ServicoBody&);  // atribuição proibida

    static int proximoIdSessao_;
    std::map<int, const Sessao*> sessoes_;
};

// CLASSE CONCRETA da interface IServico e superclasse das implementações dos
// serviços. É o HANDLE do idioma Handle-Body (template Handle<T>): guarda o ServicoBody
// (ou o corpo de uma classe derivada) e delega a ele. A aplicação passa o idSessao em
// cada operação e o serviço descobre quem está pedindo. Cópia proibida.
class Servico : public virtual IServico, public Handle<ServicoBody> {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: serviço sem sessões. */
    Servico();

    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma (não destrói as Sessoes; libera o corpo). */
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
};

#endif
