#ifndef URBANFIX_PENDENCIA_SLA_H
#define URBANFIX_PENDENCIA_SLA_H

#include <string>

// Pendência de SLA de uma ocorrência (cópia profunda).
class PendenciaSLA {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o padrão, pois todos os parâmetros têm valor padrão).
     * Entradas: id da pendência, id da ocorrência, id da equipe e estado ("Aberta" ou "Tratada").
     * Saída: pendência com esses valores.
     */
    explicit PendenciaSLA(int id = 0, int idOcorrencia = 0, int idEquipe = 0,
                          const std::string& estado = "Aberta");

    /** Construtor de cópia. Entrada: outra pendência. Saída: cópia independente. */
    PendenciaSLA(const PendenciaSLA& outra);

    /** Atribuição. Entrada: outra pendência. Saída: referência a esta pendência, igual à outra. */
    PendenciaSLA& operator=(const PendenciaSLA& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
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

private:
    int id_;
    int idOcorrencia_;
    int idEquipe_;
    std::string estado_;
};

#endif
