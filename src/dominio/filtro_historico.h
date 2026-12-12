#ifndef URBANFIX_FILTRO_HISTORICO_H
#define URBANFIX_FILTRO_HISTORICO_H

#include "data.h"
#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de FiltroHistorico: guarda os critérios da consulta. Lado "implementação" do
// idioma Handle-Body; o cliente usa a classe FiltroHistorico (o handle), que delega a este corpo.
class FiltroHistoricoBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Saída: filtro com esses critérios. */
    explicit FiltroHistoricoBody(const Data& inicio = Data(), const Data& fim = Data(),
                                 int idCidadao = 0, int idEquipe = 0);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~FiltroHistoricoBody();

    Data start() const;
    Data end() const;
    int citizenId() const;
    int teamId() const;

private:
    FiltroHistoricoBody(const FiltroHistoricoBody&);             // cópia proibida (o handle compartilha o corpo)
    FiltroHistoricoBody& operator=(const FiltroHistoricoBody&);  // atribuição proibida

    Data inicio_;
    Data fim_;
    int idCidadao_;
    int idEquipe_;
};

// Filtro do histórico de OS e do percentual de SLA.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo FiltroHistoricoBody.
class FiltroHistorico : public Handle<FiltroHistoricoBody> {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o padrão).
     * Entradas:
     *   inicio, fim - período pela data da ocorrência (Data() = sem limite)
     *   idCidadao   - cidadão a filtrar (0 = escopo da sessão)
     *   idEquipe    - equipe a filtrar (0 = escopo da sessão)
     * Saída: filtro com esses critérios.
     */
    explicit FiltroHistorico(const Data& inicio = Data(), const Data& fim = Data(),
                             int idCidadao = 0, int idEquipe = 0);

    /** Construtor de cópia. Entrada: outro filtro. Saída: filtro que compartilha o corpo do outro (valor imutável, equivale a uma cópia independente). */
    FiltroHistorico(const FiltroHistorico& outro);

    /** Atribuição. Entrada: outro filtro. Saída: referência a este filtro, igual ao outro. */
    FiltroHistorico& operator=(const FiltroHistorico& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~FiltroHistorico();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: início do período. */
    Data start() const;
    /** Entradas: nenhuma. Saída: fim do período. */
    Data end() const;
    /** Entradas: nenhuma. Saída: cidadão filtrado (0 = escopo da sessão). */
    int citizenId() const;
    /** Entradas: nenhuma. Saída: equipe filtrada (0 = escopo da sessão). */
    int teamId() const;
};

#endif
