#ifndef URBANFIX_PENDENCIA_SLA_H
#define URBANFIX_PENDENCIA_SLA_H

#include <string>

#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de PendenciaSLA: guarda os dados da pendência. Lado "implementação" do idioma
// Handle-Body; o cliente usa a classe PendenciaSLA (o handle), que delega a este corpo.
// Este corpo pode ser alterado (setStatus), então tem construtor de cópia: o handle o usa
// para o copy-on-write (separarCorpo).
class PendenciaSLABody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Saída: pendência "Aberta" sem ids. */
    explicit PendenciaSLABody(int id = 0, int idOcorrencia = 0, int idEquipe = 0,
                              const std::string& estado = "Aberta");
    /** Construtor de cópia. Entrada: outro corpo. Saída: corpo igual, com zero referências. */
    PendenciaSLABody(const PendenciaSLABody& outro);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~PendenciaSLABody();

    int id() const;
    int occurrenceId() const;
    int teamId() const;
    std::string status() const;
    void setStatus(const std::string& estado);

private:
    PendenciaSLABody& operator=(const PendenciaSLABody&);  // atribuição proibida

    int id_;
    int idOcorrencia_;
    int idEquipe_;
    std::string estado_;
};

// Pendência de SLA de uma ocorrência.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo PendenciaSLABody
// e setStatus() faz copy-on-write, para que alterar uma pendência não altere as cópias dela.
class PendenciaSLA : public Handle<PendenciaSLABody> {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o padrão, pois todos os parâmetros têm valor padrão).
     * Entradas: id da pendência, id da ocorrência, id da equipe e estado ("Aberta" ou "Tratada").
     * Saída: pendência com esses valores.
     */
    explicit PendenciaSLA(int id = 0, int idOcorrencia = 0, int idEquipe = 0,
                          const std::string& estado = "Aberta");

    /** Construtor de cópia. Entrada: outra pendência. Saída: pendência que compartilha o corpo da outra até que uma delas seja alterada (copy-on-write). */
    PendenciaSLA(const PendenciaSLA& outra);

    /** Atribuição. Entrada: outra pendência. Saída: referência a esta pendência, igual à outra. */
    PendenciaSLA& operator=(const PendenciaSLA& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~PendenciaSLA();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: id da pendência. */
    int id() const;
    /** Entradas: nenhuma. Saída: protocolo da ocorrência pendente. */
    int occurrenceId() const;
    /** Entradas: nenhuma. Saída: id da equipe responsável. */
    int teamId() const;
    /** Entradas: nenhuma. Saída: estado ("Aberta" ou "Tratada"). */
    std::string status() const;

    // ---------------- alteração ----------------

    /** Entrada: novo estado ("Aberta" ou "Tratada"). Saída: nenhuma. */
    void setStatus(const std::string& estado);
};

#endif
