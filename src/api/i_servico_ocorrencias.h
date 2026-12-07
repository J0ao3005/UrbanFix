#ifndef URBANFIX_I_SERVICO_OCORRENCIAS_H
#define URBANFIX_I_SERVICO_OCORRENCIAS_H

#include "consulta.h"
#include "dados_ocorrencia.h"
#include "filtro_ocorrencia.h"
#include "i_servico.h"
#include "ocorrencia.h"
#include "regra.h"

// INTERFACE da API: cadastro e consulta de ocorrências urbanas
// ("Cadastrar ocorrência urbana" e "Consultar ocorrência urbana").
// Classe concreta: ServicoOcorrencias (servico_ocorrencias.h). Instância:
// IFabricaUrbanFix::criarServicoOcorrencias(). Classe abstrata; cópia proibida.
class IServicoOcorrencias : public virtual IServico,
                            public Consulta<Ocorrencia, FiltroOcorrencia> {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~IServicoOcorrencias() {}

    using IServico::add;  // add(const Sessao&): int continua visível ao lado de add(Regra)

    /**
     * Registra uma ocorrência urbana (somente Cidadão cadastrado).
     * Entradas:
     *   dados      - título, data, horário, endereço/GPS, foto, categoria, porte e equipe
     *   ocorrencia - (saída) recebe a ocorrência criada, com protocolo e situação "Confirmada"
     *   idSessao   - sessão de quem pede
     * Saída: true se a ocorrência foi criada na fila exclusiva da equipe; false se alguma
     *        validação falhou (nada é gravado e 'ocorrencia' não muda).
     */
    virtual bool registrar(const DadosOcorrencia& dados, Ocorrencia& ocorrencia, int idSessao) = 0;

    /**
     * Consulta ocorrências respeitando o escopo do papel (herdada de Consulta<T, F>).
     * Entradas: filtro (período, situação e equipe) e idSessao.
     * Saída: Colecao<Ocorrencia> encontrada (vazia se não houver ou fora do escopo).
     */
    virtual Colecao<Ocorrencia> query(const FiltroOcorrencia& filtro, int idSessao) = 0;

    /**
     * Pluga uma regra da prefeitura cliente (ex.: RegraCapacidadeEquipe).
     * Entrada: regra (só a referência é guardada; ela deve existir enquanto o serviço for usado).
     * Saída: nenhuma.
     */
    virtual void add(const Regra<DadosOcorrencia>& regra) = 0;

protected:
    /** Construtor protegido. Entradas: nenhuma. */
    IServicoOcorrencias() {}
};

#endif
