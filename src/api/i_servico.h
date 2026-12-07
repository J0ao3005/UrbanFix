#ifndef URBANFIX_I_SERVICO_H
#define URBANFIX_I_SERVICO_H

#include "sessao.h"

// INTERFACE da API: contrato comum a todos os serviços (abrir e encerrar sessões).
// Não tem dados nem implementação: a classe concreta é Servico (servico.h).
// Herança VIRTUAL nas interfaces derivadas (IServicoUsuarios, IServicoOcorrencias,
// IServicoOrdensServico), para que a implementação de Servico seja a única.
// Classe abstrata: só existe por referência ou ponteiro; cópia proibida.
class IServico {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma (permite delete pela interface). */
    virtual ~IServico() {}

    /**
     * Abre uma sessão no serviço.
     * Entrada: sessão do usuário (deve continuar existindo enquanto estiver aberta).
     * Saída: idSessao (> 0) a usar nas operações, ou 0 se a sessão for inválida.
     */
    virtual int add(const Sessao& sessao) = 0;

    /**
     * Encerra uma sessão só neste serviço.
     * Entrada: idSessao devolvido por add().
     * Saída: true se a sessão existia e foi removida; false caso contrário.
     */
    virtual bool remove(int idSessao) = 0;

protected:
    /** Construtor protegido: só as classes derivadas constroem. Entradas: nenhuma. */
    IServico() {}

private:
    IServico(const IServico&);             // cópia proibida
    IServico& operator=(const IServico&);  // atribuição proibida
};

#endif
