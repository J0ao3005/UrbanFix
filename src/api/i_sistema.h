#ifndef URBANFIX_I_SISTEMA_H
#define URBANFIX_I_SISTEMA_H

#include <string>

class SistemaCompostoBody;

// COMPONENTE do padrão Composite (Sprint 9): o que todo sistema sabe fazer, seja ele
// simples (folha) ou formado por subsistemas (composto). Parte da interface System do
// professor (getName / getValue).
// Cada sistema pertence a no máximo um composto, então a estrutura é sempre uma árvore.
class Sistema {
public:
    virtual ~Sistema() {}

    /** Entradas: nenhuma. Saída: nome do sistema. */
    virtual std::string getName() const = 0;

    /** Entradas: nenhuma. Saída: ocorrências ativas ("Confirmada") do sistema e dos subsistemas. */
    virtual int getValue() const = 0;

    /** Entrada: um sistema. Saída: true se ele é este ou está em algum nível abaixo deste. */
    virtual bool contem(const Sistema& outro) const = 0;

protected:
    Sistema() {}

private:
    Sistema(const Sistema&);             // cópia proibida: a identidade importa na árvore
    Sistema& operator=(const Sistema&);

    // quem é o composto "pai" (0 se nenhum); só o SistemaComposto usa
    friend class SistemaCompostoBody;
    virtual SistemaCompostoBody* pai() const = 0;
    virtual void definirPai(SistemaCompostoBody* pai) = 0;
};

// Interface do COMPOSTO: um Sistema que também permite montar os subsistemas.
class ISistemaComposto : public Sistema {
public:
    /**
     * Entrada: subsistema (ao ser destruído, sai sozinho).
     * Saída: true se entrou; false se ele já pertence a um composto ou se formaria um ciclo.
     */
    virtual bool add(Sistema& filho) = 0;
    /** Entrada: um subsistema direto. Saída: true se estava aqui e saiu. */
    virtual bool remove(Sistema& filho) = 0;
    /** Entradas: nenhuma. Saída: quantidade de subsistemas diretos. */
    virtual int size() const = 0;
};

#endif
