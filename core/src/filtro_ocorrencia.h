#ifndef URBANFIX_FILTRO_OCORRENCIA_H
#define URBANFIX_FILTRO_OCORRENCIA_H

#include <string>

#include "data.h"

// Filtro da consulta de ocorrências (cópia profunda).
class FiltroOcorrencia {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o padrão).
     * Entradas:
     *   inicio, fim - período pela data da ocorrência (Data() = sem limite)
     *   situacao    - "Confirmada", "Realizada", "Impedida" ou "" (qualquer)
     *   idEquipe    - equipe a filtrar (0 = escopo da sessão)
     * Saída: filtro com esses critérios.
     */
    explicit FiltroOcorrencia(const Data& inicio = Data(), const Data& fim = Data(),
                              const std::string& situacao = "", int idEquipe = 0);

    /** Construtor de cópia. Entrada: outro filtro. Saída: cópia independente. */
    FiltroOcorrencia(const FiltroOcorrencia& outro);

    /** Atribuição. Entrada: outro filtro. Saída: referência a este filtro, igual ao outro. */
    FiltroOcorrencia& operator=(const FiltroOcorrencia& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~FiltroOcorrencia();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: início do período. */
    Data start() const;
    /** Entradas: nenhuma. Saída: fim do período. */
    Data end() const;
    /** Entradas: nenhuma. Saída: situação filtrada ("" = qualquer). */
    std::string status() const;
    /** Entradas: nenhuma. Saída: equipe filtrada (0 = escopo da sessão). */
    int teamId() const;

private:
    Data inicio_;
    Data fim_;
    std::string situacao_;
    int idEquipe_;
};

#endif
