#ifndef URBANFIX_ALERTA_H
#define URBANFIX_ALERTA_H

// Alerta de pendência de SLA destinado a um Gestor Público (cópia profunda).
class Alerta {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o padrão).
     * Entradas: id do Gestor destinatário e id da pendência de SLA.
     * Saída: alerta com esses valores.
     */
    explicit Alerta(int idDestinatario = 0, int idPendenciaSLA = 0);

    /** Construtor de cópia. Entrada: outro alerta. Saída: cópia independente. */
    Alerta(const Alerta& outro);

    /** Atribuição. Entrada: outro alerta. Saída: referência a este alerta, igual ao outro. */
    Alerta& operator=(const Alerta& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~Alerta();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: id do Gestor destinatário. */
    int recipientId() const;
    /** Entradas: nenhuma. Saída: id da pendência de SLA. */
    int pendingSlaId() const;

private:
    int idDest_;
    int idPendSLA_;
};

#endif
