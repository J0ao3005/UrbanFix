#ifndef URBANFIX_COLECAO_H
#define URBANFIX_COLECAO_H

#include <stdexcept>
#include <vector>

// Coleção genérica devolvida pelas consultas. É DONA dos itens (vector<T> por
// valor): a cópia é PROFUNDA, então alterar o resultado de uma consulta nunca
// altera o cadastro interno. Como é template, a implementação fica no cabeçalho.

template <class T> class Iterador;

template <class T>
class Colecao {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: coleção vazia. */
    Colecao();
    /** Construtor de cópia (profunda). Entrada: outra coleção. Saída: coleção com cópias dos itens. */
    Colecao(const Colecao& outra);
    /** Atribuição (profunda). Entrada: outra coleção. Saída: referência a esta coleção, com cópias dos itens. */
    Colecao& operator=(const Colecao& outra);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (os itens são destruídos junto). */
    virtual ~Colecao();

    // ---------------- operações ----------------

    /** Entrada: item a acrescentar (copiado). Saída: nenhuma. */
    void add(const T& item);

    /**
     * Substitui um item.
     * Entradas: índice (0 a size()-1) e o novo item.
     * Saída: nenhuma. Lança std::out_of_range se o índice for inválido.
     */
    void set(int indice, const T& item);

    /**
     * Acessa um item.
     * Entrada: índice (0 a size()-1).
     * Saída: referência constante ao item. Lança std::out_of_range se o índice for inválido.
     */
    const T& at(int indice) const;

    /** Entradas: nenhuma. Saída: iterador posicionado no primeiro item. */
    Iterador<T> iterator() const;

    /** Entradas: nenhuma. Saída: quantidade de itens. */
    int size() const;

    /** Entradas: nenhuma. Saída: true se não houver itens. */
    bool empty() const;

private:
    std::vector<T> itens_;
};

// Iterador sobre uma Colecao. Apenas aponta para a coleção: a cópia é RASA.
template <class T>
class Iterador {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: iterador sem coleção (hasNext() = false). */
    Iterador();
    /** Construtor. Entrada: coleção a percorrer. Saída: iterador no primeiro item. */
    explicit Iterador(const Colecao<T>* colecao);
    /** Construtor de cópia (rasa). Entrada: outro iterador. Saída: iterador na mesma coleção e posição. */
    Iterador(const Iterador& outro);
    /** Atribuição (rasa). Entrada: outro iterador. Saída: referência a este iterador, na mesma coleção e posição. */
    Iterador& operator=(const Iterador& outro);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói a coleção). */
    virtual ~Iterador();

    // ---------------- operações ----------------

    /** Entradas: nenhuma. Saída: true se ainda houver item a percorrer. */
    bool hasNext() const;

    /**
     * Avança.
     * Entradas: nenhuma.
     * Saída: referência constante ao item atual (e avança uma posição).
     *        Lança std::out_of_range se não houver próximo.
     */
    const T& next();

private:
    const Colecao<T>* col_;
    int pos_;
};

// ------------------------------------------------------------------ Colecao

// Construtor padrão: vetor vazio.
template <class T>
Colecao<T>::Colecao() : itens_() {}

// Construtor de cópia profunda: o vector copia cada item.
template <class T>
Colecao<T>::Colecao(const Colecao& outra) : itens_(outra.itens_) {}

// Atribuição profunda com proteção contra auto-atribuição.
template <class T>
Colecao<T>& Colecao<T>::operator=(const Colecao& outra) {
    if (this != &outra) itens_ = outra.itens_;
    return *this;
}

// Destrutor: o vector destrói os itens.
template <class T>
Colecao<T>::~Colecao() {}

template <class T>
void Colecao<T>::add(const T& item) { itens_.push_back(item); }

template <class T>
void Colecao<T>::set(int indice, const T& item) {
    if (indice < 0 || indice >= size()) throw std::out_of_range("Colecao::set: indice invalido");
    itens_[indice] = item;
}

template <class T>
const T& Colecao<T>::at(int indice) const {
    if (indice < 0 || indice >= size()) throw std::out_of_range("Colecao::at: indice invalido");
    return itens_[indice];
}

template <class T>
Iterador<T> Colecao<T>::iterator() const { return Iterador<T>(this); }

template <class T>
int Colecao<T>::size() const { return static_cast<int>(itens_.size()); }

template <class T>
bool Colecao<T>::empty() const { return itens_.empty(); }

// ------------------------------------------------------------------ Iterador

template <class T>
Iterador<T>::Iterador() : col_(0), pos_(0) {}

template <class T>
Iterador<T>::Iterador(const Colecao<T>* colecao) : col_(colecao), pos_(0) {}

// Cópia rasa: copia o ponteiro e a posição.
template <class T>
Iterador<T>::Iterador(const Iterador& outro) : col_(outro.col_), pos_(outro.pos_) {}

template <class T>
Iterador<T>& Iterador<T>::operator=(const Iterador& outro) {
    if (this != &outro) {
        col_ = outro.col_;
        pos_ = outro.pos_;
    }
    return *this;
}

template <class T>
Iterador<T>::~Iterador() {}

template <class T>
bool Iterador<T>::hasNext() const { return col_ != 0 && pos_ < col_->size(); }

template <class T>
const T& Iterador<T>::next() {
    if (!hasNext()) throw std::out_of_range("Iterador::next: fim da colecao");
    return col_->at(pos_++);
}

#endif
