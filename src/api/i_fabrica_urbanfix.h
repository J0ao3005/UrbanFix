#ifndef URBANFIX_I_FABRICA_URBANFIX_H
#define URBANFIX_I_FABRICA_URBANFIX_H

#include "dados_ocorrencia.h"
#include "i_servico_ocorrencias.h"
#include "i_servico_ordens_servico.h"
#include "i_servico_usuarios.h"
#include "regra.h"
#include "i_sistema.h"

// INTERFACE da FÁBRICA ABSTRATA do componente UrbanFix (Sprint 7).
// É o ÚNICO ponto de entrada da camada de apresentação no componente: o cliente
// obtém a fábrica com criarFabricaUrbanFix() e, por ela, todos os serviços e regras.
//
// Posse dos objetos: a fábrica é a DONA de tudo o que cria. Os métodos devolvem
// REFERÊNCIAS (o cliente nunca usa new nem delete nos serviços); ao destruir a
// fábrica (delete na própria fábrica), todos os objetos criados por ela são
// destruídos, na ordem inversa da criação.
//
// Classe abstrata; cópia proibida. Classe concreta: FabricaUrbanFix (camada de serviços).
class IFabricaUrbanFix {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma (destrói todos os objetos criados). */
    virtual ~IFabricaUrbanFix() {}

    /**
     * Cria um serviço de usuários.
     * Entradas: nenhuma.
     * Saída: referência ao novo serviço (pertence à fábrica; válido enquanto ela existir).
     */
    virtual IServicoUsuarios& criarServicoUsuarios() = 0;

    /**
     * Cria um serviço de ocorrências.
     * Entradas: nenhuma.
     * Saída: referência ao novo serviço (pertence à fábrica; válido enquanto ela existir).
     */
    virtual IServicoOcorrencias& criarServicoOcorrencias() = 0;

    /**
     * Cria um serviço de ordens de serviço.
     * Entradas: nenhuma.
     * Saída: referência ao novo serviço (pertence à fábrica; válido enquanto ela existir).
     */
    virtual IServicoOrdensServico& criarServicoOrdensServico() = 0;

    /**
     * Cria a regra de capacidade da prefeitura (seção 3.2 do Projeto da API).
     * Entradas: maxAtivas e maxPesadosDia (a prefeitura usa 5 e 1).
     * Saída: referência à nova regra (pertence à fábrica; válida enquanto ela existir).
     */
    virtual Regra<DadosOcorrencia>& criarRegraCapacidadeEquipe(int maxAtivas, int maxPesadosDia) = 0;

    /**
     * Cria um subsistema simples (folha do Composite, Sprint 9).
     * Entradas: nome e id da equipe. Saída: referência (pertence à fábrica).
     */
    virtual Sistema& criarSistemaEquipe(const std::string& nome, int idEquipe) = 0;

    /**
     * Cria um sistema composto, sem subsistemas.
     * Entrada: nome. Saída: referência (pertence à fábrica).
     */
    virtual ISistemaComposto& criarSistemaComposto(const std::string& nome) = 0;

    /**
     * Entradas: nenhuma.
     * Saída: quantidade de objetos (serviços e regras) que pertencem à fábrica neste momento.
     */
    virtual int quantidadeObjetos() const = 0;

protected:
    /** Construtor protegido: só as classes derivadas constroem. Entradas: nenhuma. */
    IFabricaUrbanFix() {}

private:
    IFabricaUrbanFix(const IFabricaUrbanFix&);             // cópia proibida
    IFabricaUrbanFix& operator=(const IFabricaUrbanFix&);  // atribuição proibida
};

/**
 * Função global de entrada do componente (fábrica de fábricas).
 * Entradas: nenhuma.
 * Saída: nova fábrica, sem objetos. O chamador é o dono da FÁBRICA e a libera com
 *        delete; isso destrói também tudo o que ela criou.
 */
IFabricaUrbanFix* criarFabricaUrbanFix();

#endif
