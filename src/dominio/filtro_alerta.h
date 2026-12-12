#ifndef URBANFIX_FILTRO_ALERTA_H
#define URBANFIX_FILTRO_ALERTA_H

#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de FiltroAlerta: vazio, pois o filtro não tem critérios. Existe para que a
// classe siga o mesmo idioma Handle-Body das demais.
class FiltroAlertaBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle). Entradas: nenhuma. Saída: corpo vazio. */
    FiltroAlertaBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~FiltroAlertaBody();

private:
    FiltroAlertaBody(const FiltroAlertaBody&);             // cópia proibida (o handle compartilha o corpo)
    FiltroAlertaBody& operator=(const FiltroAlertaBody&);  // atribuição proibida
};

// Filtro da consulta de alertas: não tem critérios, pois a Sessao já delimita
// os alertas do usuário. Existe para manter o contrato Consulta<T, F>.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo FiltroAlertaBody.
class FiltroAlerta : public Handle<FiltroAlertaBody> {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: filtro vazio. */
    FiltroAlerta();
    /** Construtor de cópia. Entrada: outro filtro. Saída: filtro que compartilha o corpo do outro. */
    FiltroAlerta(const FiltroAlerta& outro);
    /** Atribuição. Entrada: outro filtro. Saída: referência a este filtro. */
    FiltroAlerta& operator=(const FiltroAlerta& outro);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~FiltroAlerta();
};

#endif
