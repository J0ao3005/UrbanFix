#ifndef URBANFIX_FABRICA_URBANFIX_H
#define URBANFIX_FABRICA_URBANFIX_H

#include <vector>

#include "handle_body.h"
#include "handle_body_apoio.h"
#include "i_fabrica_urbanfix.h"
#include "sistema_composto.h"
#include "sistema_equipe.h"

// CORPO (Body) de FabricaUrbanFix: guarda um ponteiro para cada objeto criado (composição:
// é o dono) e os destrói no destrutor, na ordem inversa da criação. Usa as funções de
// fabricação da camada de serviços (fabrica.h) para instanciar as classes concretas.
// Lado "implementação" do idioma Handle-Body; a FabricaUrbanFix (handle) delega a este corpo.
class FabricaUrbanFixBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle). Entradas: nenhuma. Saída: corpo sem objetos. */
    FabricaUrbanFixBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (destrói todos os objetos criados). */
    virtual ~FabricaUrbanFixBody();

    IServicoUsuarios& criarServicoUsuarios();
    IServicoOcorrencias& criarServicoOcorrencias();
    IServicoOrdensServico& criarServicoOrdensServico();
    Regra<DadosOcorrencia>& criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia);
    Sistema& criarSistemaEquipe(const std::string& nome, int idEquipe);
    ISistemaComposto& criarSistemaComposto(const std::string& nome);
    int quantidadeObjetos() const;

private:
    FabricaUrbanFixBody(const FabricaUrbanFixBody&);             // cópia proibida
    FabricaUrbanFixBody& operator=(const FabricaUrbanFixBody&);  // atribuição proibida

    /** Um objeto criado, guardado pelo tipo base que sabe destruí-lo. */
    struct Objeto {
        IServico* servico;                // não nulo se o objeto for um serviço
        Regra<DadosOcorrencia>* regra;    // não nulo se o objeto for uma regra
        Sistema* sistema;                 // não nulo se o objeto for um sistema
    };

    std::vector<Objeto> objetos_;  // em ordem de criação
};

// CLASSE CONCRETA da fábrica abstrata IFabricaUrbanFix (camada de serviços).
// É o HANDLE do idioma Handle-Body (template Handle<T>): o FabricaUrbanFixBody é o dono dos
// objetos criados e é destruído junto com a fábrica. Cópia proibida.
class FabricaUrbanFix : public IFabricaUrbanFix, public Handle<FabricaUrbanFixBody> {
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

    /** Entradas: nome e id da equipe. Saída: nova folha do Composite (pertence à fábrica). */
    virtual Sistema& criarSistemaEquipe(const std::string& nome, int idEquipe);

    /** Entrada: nome. Saída: novo SistemaComposto (pertence à fábrica). */
    virtual ISistemaComposto& criarSistemaComposto(const std::string& nome);

    /** Entradas: nenhuma. Saída: quantidade de objetos que pertencem à fábrica. */
    virtual int quantidadeObjetos() const;

private:
    FabricaUrbanFix(const FabricaUrbanFix&);             // cópia proibida
    FabricaUrbanFix& operator=(const FabricaUrbanFix&);  // atribuição proibida
};

#endif
