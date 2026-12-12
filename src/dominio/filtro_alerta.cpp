#include "filtro_alerta.h"

// ------------------------------------------------------------------ corpo (FiltroAlertaBody)

// Construtor padrão: não há campos.
FiltroAlertaBody::FiltroAlertaBody() {}

// Destrutor.
FiltroAlertaBody::~FiltroAlertaBody() {}

// ------------------------------------------------------------------ handle (FiltroAlerta)

// Construtor padrão: o Handle<FiltroAlertaBody> cria o corpo padrão.
FiltroAlerta::FiltroAlerta() : Handle<FiltroAlertaBody>() {}

// Construtor de cópia: compartilha o corpo (mais uma referência).
FiltroAlerta::FiltroAlerta(const FiltroAlerta& outro) : Handle<FiltroAlertaBody>(outro) {}

// Atribuição: o Handle<FiltroAlertaBody> cuida da contagem de referências e da auto-atribuição.
FiltroAlerta& FiltroAlerta::operator=(const FiltroAlerta& outro) {
    Handle<FiltroAlertaBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<FiltroAlertaBody> solta a referência.
FiltroAlerta::~FiltroAlerta() {}
