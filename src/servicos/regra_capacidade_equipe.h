#ifndef URBANFIX_REGRA_CAPACIDADE_EQUIPE_H
#define URBANFIX_REGRA_CAPACIDADE_EQUIPE_H

#include "dados_ocorrencia.h"
#include "handle_body.h"
#include "handle_body_apoio.h"
#include "regra.h"

// CORPO (Body) de RegraCapacidadeEquipe: guarda os limites e consulta o Repositorio. Lado
// "implementação" do idioma Handle-Body; a RegraCapacidadeEquipe (handle) delega a este corpo.
class RegraCapacidadeEquipeBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Entradas: maxAtivas e maxPesadosDia. Saída: corpo com esses limites. */
    explicit RegraCapacidadeEquipeBody(int maxAtivas = 5, int maxPesadosDia = 1);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~RegraCapacidadeEquipeBody();

    bool allows(const DadosOcorrencia& d) const;
    int maxActive() const;
    int maxHeavyPerDay() const;

private:
    RegraCapacidadeEquipeBody(const RegraCapacidadeEquipeBody&);             // cópia proibida
    RegraCapacidadeEquipeBody& operator=(const RegraCapacidadeEquipeBody&);  // atribuição proibida

    int maxAtivas_;
    int maxPesadosDia_;
};

// Regra da prefeitura cliente (seção 3.2 do Projeto da API): limita a equipe a
// no máximo 5 ocorrências ativas e a 1 serviço "Pesado" por dia. Consulta o
// Repositorio. Plugada com ocorrencias.add(regra). Cópia proibida (herdada de Regra).
// HANDLE do idioma Handle-Body (template Handle<T>): delega ao RegraCapacidadeEquipeBody.
class RegraCapacidadeEquipe : public Regra<DadosOcorrencia>, public Handle<RegraCapacidadeEquipeBody> {
public:
    /**
     * Construtor (também é o padrão).
     * Entradas: maxAtivas (padrão 5) e maxPesadosDia (padrão 1).
     * Saída: regra configurada com esses limites.
     */
    explicit RegraCapacidadeEquipe(int maxAtivas = 5, int maxPesadosDia = 1);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo). */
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
};

#endif
