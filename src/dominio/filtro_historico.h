#ifndef URBANFIX_FILTRO_HISTORICO_H
#define URBANFIX_FILTRO_HISTORICO_H

#include "data.h"

// Filtro do histórico de OS e do percentual de SLA (cópia profunda).
class FiltroHistorico {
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

    /** Construtor de cópia. Entrada: outro filtro. Saída: cópia independente. */
    FiltroHistorico(const FiltroHistorico& outro);

    /** Atribuição. Entrada: outro filtro. Saída: referência a este filtro, igual ao outro. */
    FiltroHistorico& operator=(const FiltroHistorico& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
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

private:
    Data inicio_;
    Data fim_;
    int idCidadao_;
    int idEquipe_;
};

#endif
