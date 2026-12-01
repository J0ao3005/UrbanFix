#ifndef URBANFIX_FILTRO_ALERTA_H
#define URBANFIX_FILTRO_ALERTA_H

// Filtro da consulta de alertas: não tem critérios, pois a Sessao já delimita
// os alertas do usuário. Existe para manter o contrato Consulta<T, F>.
class FiltroAlerta {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: filtro vazio. */
    FiltroAlerta();
    /** Construtor de cópia. Entrada: outro filtro. Saída: filtro equivalente. */
    FiltroAlerta(const FiltroAlerta& outro);
    /** Atribuição. Entrada: outro filtro. Saída: referência a este filtro. */
    FiltroAlerta& operator=(const FiltroAlerta& outro);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~FiltroAlerta();
};

#endif
