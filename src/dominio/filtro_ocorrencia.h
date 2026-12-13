#ifndef URBANFIX_FILTRO_OCORRENCIA_H
#define URBANFIX_FILTRO_OCORRENCIA_H

#include <string>

#include "data.h"
#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de FiltroOcorrencia: guarda os critérios da consulta. Lado "implementação" do
// idioma Handle-Body; o cliente usa a classe FiltroOcorrencia (o handle), que delega a este corpo.
class FiltroOcorrenciaBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Saída: filtro com esses critérios. */
    explicit FiltroOcorrenciaBody(const Data& inicio = Data(), const Data& fim = Data(),
                                  const std::string& situacao = "", int idEquipe = 0);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~FiltroOcorrenciaBody();

    Data start() const;
    Data end() const;
    std::string status() const;
    int teamId() const;

private:
    FiltroOcorrenciaBody(const FiltroOcorrenciaBody&);             // cópia proibida (o handle compartilha o corpo)
    FiltroOcorrenciaBody& operator=(const FiltroOcorrenciaBody&);  // atribuição proibida

    Data inicio_;
    Data fim_;
    std::string situacao_;
    int idEquipe_;
};

// Filtro da consulta de ocorrências.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo FiltroOcorrenciaBody.
class FiltroOcorrencia : public Handle<FiltroOcorrenciaBody> {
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

    /** Construtor de cópia. Entrada: outro filtro. Saída: filtro que compartilha o corpo do outro (valor imutável, equivale a uma cópia independente). */
    FiltroOcorrencia(const FiltroOcorrencia& outro);

    /** Atribuição. Entrada: outro filtro. Saída: referência a este filtro, igual ao outro. */
    FiltroOcorrencia& operator=(const FiltroOcorrencia& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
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
};

#endif
