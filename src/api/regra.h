#ifndef URBANFIX_REGRA_H
#define URBANFIX_REGRA_H

// Interface (ponto de extensão do framework): a prefeitura cliente implementa a
// sua regra de validação e a pluga no serviço com add(regra). As regras só
// RESTRINGEM: o serviço sempre aplica as validações do núcleo antes de consultá-las.
// Classe abstrata: só existe por referência; cópia proibida.
template <class T>
class Regra {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: regra (usado pelas subclasses). */
    Regra() {}

    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~Regra() {}

    /**
     * Avalia os dados.
     * Entrada: dados a validar (ex.: DadosOcorrencia).
     * Saída: true se a regra aceita os dados; false se recusa.
     */
    virtual bool allows(const T& dados) const = 0;

private:
    Regra(const Regra&);             // cópia proibida
    Regra& operator=(const Regra&);  // atribuição proibida
};

#endif
