#ifndef URBANFIX_REGRA_CAPACIDADE_EQUIPE_H
#define URBANFIX_REGRA_CAPACIDADE_EQUIPE_H

#include "dados_ocorrencia.h"
#include "regra.h"

// Regra da prefeitura cliente (seção 3.2 do Projeto da API): limita a equipe a
// no máximo 5 ocorrências ativas e a 1 serviço "Pesado" por dia. Consulta o
// Repositorio. Plugada com ocorrencias.add(regra). Cópia proibida (herdada de Regra).
class RegraCapacidadeEquipe : public Regra<DadosOcorrencia> {
public:
    /**
     * Construtor (também é o padrão).
     * Entradas: maxAtivas (padrão 5) e maxPesadosDia (padrão 1).
     * Saída: regra configurada com esses limites.
     */
    explicit RegraCapacidadeEquipe(int maxAtivas = 5, int maxPesadosDia = 1);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~RegraCapacidadeEquipe();

    /**
     * Verifica a capacidade da equipe informada nos dados.
     * Entrada: dados da ocorrência (usa equipe, porte e data).
     * Saída: false se a equipe já tem maxAtivas ocorrências "Confirmada" ou, para porte
     *        "Pesado", se já tem maxPesadosDia serviços pesados na data; true caso contrário.
     */
    virtual bool allows(const DadosOcorrencia& d) const;

    /** Entradas: nenhuma. Saída: limite de ocorrências ativas. */
    int maxActive() const;
    /** Entradas: nenhuma. Saída: limite de serviços pesados por dia. */
    int maxHeavyPerDay() const;

private:
    int maxAtivas_;
    int maxPesadosDia_;
};

#endif
