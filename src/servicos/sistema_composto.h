#ifndef URBANFIX_SISTEMA_COMPOSTO_H
#define URBANFIX_SISTEMA_COMPOSTO_H

#include <string>
#include <vector>

#include "handle_body.h"
#include "handle_body_apoio.h"
#include "i_sistema.h"

// CORPO (Body) de SistemaComposto: a lista de subsistemas. Não é dono deles (a fábrica ou
// quem os criou é que os destrói); na destruição, apenas os libera.
class SistemaCompostoBody : public Body {
public:
    SistemaCompostoBody() : nome_(), filhos_(), pai_(0) {}
    explicit SistemaCompostoBody(const std::string& nome) : nome_(nome), filhos_(), pai_(0) {}
    virtual ~SistemaCompostoBody();

    bool add(const Sistema& dono, Sistema& filho);
    bool remove(Sistema& filho);
    int getValue() const;
    bool contem(const Sistema& outro) const;

    std::string nome_;
    std::vector<Sistema*> filhos_;  // em ordem de inclusão
    SistemaCompostoBody* pai_;

private:
    SistemaCompostoBody(const SistemaCompostoBody&);             // cópia proibida
    SistemaCompostoBody& operator=(const SistemaCompostoBody&);
};

// COMPOSTO do Composite (handle): um sistema feito de outros sistemas, que podem ser
// folhas ou outros compostos, em quantos níveis forem necessários.
class SistemaComposto : public ISistemaComposto, public Handle<SistemaCompostoBody> {
public:
    explicit SistemaComposto(const std::string& nome);
    /** Sai do composto a que pertence e libera os subsistemas. */
    virtual ~SistemaComposto();

    virtual bool add(Sistema& filho);
    virtual bool remove(Sistema& filho);
    virtual int size() const;

    virtual std::string getName() const;
    virtual int getValue() const;
    virtual bool contem(const Sistema& outro) const;

private:
    virtual SistemaCompostoBody* pai() const;
    virtual void definirPai(SistemaCompostoBody* pai);
};

#endif
