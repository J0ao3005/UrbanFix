#ifndef URBANFIX_ALERTA_H
#define URBANFIX_ALERTA_H

#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de Alerta: guarda o destinatário e a pendência. Lado "implementação" do idioma
// Handle-Body; o cliente usa a classe Alerta (o handle), que delega a este corpo.
class AlertaBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Saída: alerta com esses valores. */
    explicit AlertaBody(int idDestinatario = 0, int idPendenciaSLA = 0);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~AlertaBody();

    int recipientId() const;
    int pendingSlaId() const;

private:
    AlertaBody(const AlertaBody&);             // cópia proibida (o handle compartilha o corpo)
    AlertaBody& operator=(const AlertaBody&);  // atribuição proibida

    int idDest_;
    int idPendSLA_;
};

// Alerta de pendência de SLA destinado a um Gestor Público.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo AlertaBody.
class Alerta : public Handle<AlertaBody> {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o padrão).
     * Entradas: id do Gestor destinatário e id da pendência de SLA.
     * Saída: alerta com esses valores.
     */
    explicit Alerta(int idDestinatario = 0, int idPendenciaSLA = 0);

    /** Construtor de cópia. Entrada: outro alerta. Saída: alerta que compartilha o corpo do outro (valor imutável, equivale a uma cópia independente). */
    Alerta(const Alerta& outro);

    /** Atribuição. Entrada: outro alerta. Saída: referência a este alerta, igual ao outro. */
    Alerta& operator=(const Alerta& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~Alerta();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: id do Gestor destinatário. */
    int recipientId() const;
    /** Entradas: nenhuma. Saída: id da pendência de SLA. */
    int pendingSlaId() const;
};

#endif
