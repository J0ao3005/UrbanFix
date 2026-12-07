#ifndef URBANFIX_FABRICA_URBANFIX_H
#define URBANFIX_FABRICA_URBANFIX_H

#include <vector>

#include "i_fabrica_urbanfix.h"

// CLASSE CONCRETA da fábrica abstrata IFabricaUrbanFix (camada de serviços).
// Guarda um ponteiro para cada objeto criado (composição: a fábrica é a dona) e
// os destrói no destrutor, na ordem inversa da criação. Usa as funções de
// fabricação da camada de serviços (fabrica.h) para instanciar as classes concretas.
// Cópia proibida.
class FabricaUrbanFix : public IFabricaUrbanFix {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: fábrica sem objetos. */
    FabricaUrbanFix();

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (destrói todos os objetos criados). */
    virtual ~FabricaUrbanFix();

    /** Entradas: nenhuma. Saída: novo ServicoUsuarios, visto pela interface (pertence à fábrica). */
    virtual IServicoUsuarios& criarServicoUsuarios();

    /** Entradas: nenhuma. Saída: novo ServicoOcorrencias, visto pela interface (pertence à fábrica). */
    virtual IServicoOcorrencias& criarServicoOcorrencias();

    /** Entradas: nenhuma. Saída: novo ServicoOrdensServico, visto pela interface (pertence à fábrica). */
    virtual IServicoOrdensServico& criarServicoOrdensServico();

    /**
     * Entradas: maxAtivas e maxPesadosDia.
     * Saída: nova RegraCapacidadeEquipe, vista pela interface Regra (pertence à fábrica).
     */
    virtual Regra<DadosOcorrencia>& criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia);

    /** Entradas: nenhuma. Saída: quantidade de objetos que pertencem à fábrica. */
    virtual int quantidadeObjetos() const;

private:
    FabricaUrbanFix(const FabricaUrbanFix&);             // cópia proibida
    FabricaUrbanFix& operator=(const FabricaUrbanFix&);  // atribuição proibida

    /** Um objeto criado, guardado pelo tipo base que sabe destruí-lo. */
    struct Objeto {
        IServico* servico;                // não nulo se o objeto for um serviço
        Regra<DadosOcorrencia>* regra;    // não nulo se o objeto for uma regra
    };

    std::vector<Objeto> objetos_;  // em ordem de criação
};

#endif
