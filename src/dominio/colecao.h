#ifndef URBANFIX_COLECAO_H
#define URBANFIX_COLECAO_H

#include <stdexcept>
#include <vector>

#include "handle_body.h"
#include "handle_body_apoio.h"

// Coleção genérica devolvida pelas consultas, no idioma Handle-Body: ColecaoBody<T> (corpo)
// é DONO dos itens (vector<T> por valor) e Colecao<T> (handle) só delega a ele. A cópia da
// Colecao compartilha o corpo (contagem de referências), mas add() e set() fazem
// copy-on-write: alterar uma coleção nunca altera as cópias dela, então alterar o resultado
// de uma consulta nunca altera o cadastro interno. Como é template, tudo fica no cabeçalho.

template <class T> class Colecao;
template <class T> class Iterador;

// CORPO (Body) de Colecao<T>: guarda os itens e implementa as operações. Tem construtor de
// cópia, usado pelo copy-on-write (separarCorpo).
template <class T>
class ColecaoBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle). Entradas: nenhuma. Saída: corpo sem itens. */
    ColecaoBody();
    /** Construtor de cópia. Entrada: outro corpo. Saída: corpo com cópias dos itens e zero referências. */
    ColecaoBody(const ColecaoBody& outro);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (os itens são destruídos junto). */
    virtual ~ColecaoBody();

    void add(const T& item);
    void set(int indice, const T& item);
    const T& at(int indice) const;
    int size() const;
    bool empty() const;

private:
    ColecaoBody& operator=(const ColecaoBody&);  // atribuição proibida

    std::vector<T> itens_;
};

// HANDLE do idioma Handle-Body (template Handle<T>) sobre o corpo ColecaoBody<T>.
template <class T>
class Colecao : public Handle<ColecaoBody<T> > {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: coleção vazia. */
    Colecao();
    /** Construtor de cópia. Entrada: outra coleção. Saída: coleção que compartilha o corpo da outra até que uma delas seja alterada (copy-on-write). */
    Colecao(const Colecao& outra);
    /** Atribuição. Entrada: outra coleção. Saída: referência a esta coleção, que passa a compartilhar o corpo da outra. */
    Colecao& operator=(const Colecao& outra);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo, e os itens, quando for a última referência). */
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
};

// CORPO (Body) de Iterador<T>: guarda a coleção percorrida e a posição. Tem construtor de
// cópia, usado pelo copy-on-write (separarCorpo) quando next() avança um iterador copiado.
template <class T>
class IteradorBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Entrada: coleção a percorrer (ou 0). Saída: corpo na posição 0. */
    explicit IteradorBody(const Colecao<T>* colecao = 0);
    /** Construtor de cópia. Entrada: outro corpo. Saída: corpo na mesma coleção e posição, com zero referências. */
    IteradorBody(const IteradorBody& outro);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não destrói a coleção). */
    virtual ~IteradorBody();

    bool hasNext() const;
    const T& next();

private:
    IteradorBody& operator=(const IteradorBody&);  // atribuição proibida

    const Colecao<T>* col_;
    int pos_;
};

// Iterador sobre uma Colecao. Apenas aponta para a coleção (cópia RASA) e guarda a posição.
// HANDLE do idioma Handle-Body (template Handle<T>) sobre o corpo IteradorBody<T>; next()
// faz copy-on-write, então cada cópia do iterador anda na sua própria posição.
template <class T>
class Iterador : public Handle<IteradorBody<T> > {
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
};

// ------------------------------------------------------------------ ColecaoBody

// Construtor padrão: vetor vazio.
template <class T>
ColecaoBody<T>::ColecaoBody() : itens_() {}

// Construtor de cópia: o vector copia cada item; o contador de referências recomeça em zero.
template <class T>
ColecaoBody<T>::ColecaoBody(const ColecaoBody& outro) : Body(), itens_(outro.itens_) {}

// Destrutor: o vector destrói os itens.
template <class T>
ColecaoBody<T>::~ColecaoBody() {}

template <class T>
void ColecaoBody<T>::add(const T& item) { itens_.push_back(item); }

template <class T>
void ColecaoBody<T>::set(int indice, const T& item) {
    if (indice < 0 || indice >= size()) throw std::out_of_range("Colecao::set: indice invalido");
    itens_[indice] = item;
}

template <class T>
const T& ColecaoBody<T>::at(int indice) const {
    if (indice < 0 || indice >= size()) throw std::out_of_range("Colecao::at: indice invalido");
    return itens_[indice];
}

template <class T>
int ColecaoBody<T>::size() const { return static_cast<int>(itens_.size()); }

template <class T>
bool ColecaoBody<T>::empty() const { return itens_.empty(); }

// ------------------------------------------------------------------ Colecao (handle)

// Construtor padrão: o Handle cria o corpo padrão (sem itens).
template <class T>
Colecao<T>::Colecao() : Handle<ColecaoBody<T> >() {}

// Construtor de cópia: compartilha o corpo (mais uma referência).
template <class T>
Colecao<T>::Colecao(const Colecao& outra) : Handle<ColecaoBody<T> >(outra) {}

// Atribuição: o Handle cuida da contagem de referências e da auto-atribuição.
template <class T>
Colecao<T>& Colecao<T>::operator=(const Colecao& outra) {
    Handle<ColecaoBody<T> >::operator=(outra);
    return *this;
}

// Destrutor: o Handle solta a referência (os itens somem com a última).
template <class T>
Colecao<T>::~Colecao() {}

// Altera a coleção: copy-on-write, para não mudar as outras cópias que dividem o corpo.
template <class T>
void Colecao<T>::add(const T& item) {
    separarCorpo(this->pImpl_);
    this->pImpl_->add(item);
}

template <class T>
void Colecao<T>::set(int indice, const T& item) {
    separarCorpo(this->pImpl_);
    this->pImpl_->set(indice, item);
}

template <class T>
const T& Colecao<T>::at(int indice) const { return this->pImpl_->at(indice); }

template <class T>
Iterador<T> Colecao<T>::iterator() const { return Iterador<T>(this); }

template <class T>
int Colecao<T>::size() const { return this->pImpl_->size(); }

template <class T>
bool Colecao<T>::empty() const { return this->pImpl_->empty(); }

// ------------------------------------------------------------------ IteradorBody

template <class T>
IteradorBody<T>::IteradorBody(const Colecao<T>* colecao) : col_(colecao), pos_(0) {}

// Construtor de cópia: copia o ponteiro e a posição; o contador de referências recomeça em zero.
template <class T>
IteradorBody<T>::IteradorBody(const IteradorBody& outro) : Body(), col_(outro.col_), pos_(outro.pos_) {}

template <class T>
IteradorBody<T>::~IteradorBody() {}

template <class T>
bool IteradorBody<T>::hasNext() const { return col_ != 0 && pos_ < col_->size(); }

template <class T>
const T& IteradorBody<T>::next() {
    if (!hasNext()) throw std::out_of_range("Iterador::next: fim da colecao");
    return col_->at(pos_++);
}

// ------------------------------------------------------------------ Iterador (handle)

// Construtor padrão: o Handle cria o corpo padrão (sem coleção).
template <class T>
Iterador<T>::Iterador() : Handle<IteradorBody<T> >() {}

// Construtor com coleção: troca o corpo padrão pelo corpo que aponta para a coleção.
template <class T>
Iterador<T>::Iterador(const Colecao<T>* colecao) : Handle<IteradorBody<T> >() {
    trocarCorpo(this->pImpl_, new IteradorBody<T>(colecao));
}

// Cópia rasa: compartilha o corpo (mesma coleção e mesma posição).
template <class T>
Iterador<T>::Iterador(const Iterador& outro) : Handle<IteradorBody<T> >(outro) {}

template <class T>
Iterador<T>& Iterador<T>::operator=(const Iterador& outro) {
    Handle<IteradorBody<T> >::operator=(outro);
    return *this;
}

template <class T>
Iterador<T>::~Iterador() {}

template <class T>
bool Iterador<T>::hasNext() const { return this->pImpl_->hasNext(); }

// Avança a posição: copy-on-write, para que as cópias do iterador andem de forma independente.
template <class T>
const T& Iterador<T>::next() {
    separarCorpo(this->pImpl_);
    return this->pImpl_->next();
}

#endif
