#ifndef URBANFIX_SISTEMA_EQUIPE_H
#define URBANFIX_SISTEMA_EQUIPE_H

#include <string>

#include "handle_body.h"
#include "handle_body_apoio.h"
#include "i_sistema.h"

// CORPO (Body) de SistemaEquipe: nome, equipe e o composto a que pertence.
class SistemaEquipeBody : public Body {
public:
    SistemaEquipeBody() : nome_(), idEquipe_(0), pai_(0) {}
    SistemaEquipeBody(const std::string& nome, int idEquipe)
        : nome_(nome), idEquipe_(idEquipe), pai_(0) {}

    std::string nome_;
    int idEquipe_;
    SistemaCompostoBody* pai_;
};

// FOLHA do Composite (handle): o subsistema de uma equipe de campo, sem nada dentro.
class SistemaEquipe : public Sistema, public Handle<SistemaEquipeBody> {
public:
    /** Entradas: nome do subsistema e id da equipe. */
    SistemaEquipe(const std::string& nome, int idEquipe);
    /** Sai do composto a que pertence, se houver. */
    virtual ~SistemaEquipe();

    virtual std::string getName() const;
    virtual int getValue() const;
    virtual bool contem(const Sistema& outro) const;

private:
    virtual SistemaCompostoBody* pai() const;
    virtual void definirPai(SistemaCompostoBody* pai);
};

#endif
