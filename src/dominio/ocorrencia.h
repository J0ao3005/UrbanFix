#ifndef URBANFIX_OCORRENCIA_H
#define URBANFIX_OCORRENCIA_H

#include <string>

#include "dados_ocorrencia.h"
#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de Ocorrencia: guarda protocolo, cidadão, equipe, dados e situação.
// Lado "implementação" do idioma Handle-Body; o cliente usa a classe Ocorrencia (o handle),
// que delega a este corpo.
class OcorrenciaBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle). Saída: ocorrência vazia (id 0, sem situação). */
    OcorrenciaBody();
    /** Construtor com valores. Entradas: id, idCidadao, dados e situação. Saída: corpo com esses valores. */
    OcorrenciaBody(int id, int idCidadao, const DadosOcorrencia& dados, const std::string& situacao);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (os dados são destruídos junto). */
    virtual ~OcorrenciaBody();

    int id() const;
    int citizenId() const;
    int teamId() const;
    const DadosOcorrencia& details() const;
    std::string weight() const;
    std::string status() const;

private:
    OcorrenciaBody(const OcorrenciaBody&);             // cópia proibida (o handle compartilha o corpo)
    OcorrenciaBody& operator=(const OcorrenciaBody&);  // atribuição proibida

    int id_;
    int idCidadao_;
    int idEquipe_;
    DadosOcorrencia dados_;
    std::string situacao_;
};

// Ocorrência urbana registrada. Compõe DadosOcorrencia por valor.
// O id é o número de protocolo. A situação só muda quando o serviço grava uma
// nova Ocorrencia no Repositorio (não há setter público).
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo OcorrenciaBody.
class Ocorrencia : public Handle<OcorrenciaBody> {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: ocorrência vazia (id 0, sem situação). */
    Ocorrencia();

    /**
     * Construtor com valores.
     * Entradas:
     *   id        - número de protocolo
     *   idCidadao - id do Cidadão que abriu a ocorrência
     *   dados     - dados informados (copiados por valor; a equipe vem de dados.teamId())
     *   situacao  - "Confirmada", "Realizada" ou "Impedida"
     * Saída: ocorrência com esses valores.
     */
    Ocorrencia(int id, int idCidadao, const DadosOcorrencia& dados, const std::string& situacao);

    /** Construtor de cópia. Entrada: outra ocorrência. Saída: ocorrência que compartilha o corpo da outra (valor imutável, equivale a uma cópia independente). */
    Ocorrencia(const Ocorrencia& outra);

    /** Atribuição. Entrada: outra ocorrência. Saída: referência a esta ocorrência, igual à outra. */
    Ocorrencia& operator=(const Ocorrencia& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~Ocorrencia();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: número de protocolo. */
    int id() const;
    /** Entradas: nenhuma. Saída: id do Cidadão que abriu. */
    int citizenId() const;
    /** Entradas: nenhuma. Saída: id da equipe exclusiva da ocorrência. */
    int teamId() const;
    /** Entradas: nenhuma. Saída: referência constante aos dados informados. */
    const DadosOcorrencia& details() const;
    /** Entradas: nenhuma. Saída: porte ("Leve" ou "Pesado"). */
    std::string weight() const;
    /** Entradas: nenhuma. Saída: situação ("Confirmada", "Realizada" ou "Impedida"). */
    std::string status() const;
};

#endif
