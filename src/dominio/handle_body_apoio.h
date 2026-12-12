#ifndef URBANFIX_HANDLE_BODY_APOIO_H
#define URBANFIX_HANDLE_BODY_APOIO_H

// Funções de apoio às classes que usam o template Handle<T> / Body (handle_body.h).
// O template do professor só sabe criar o corpo padrão (new T) e compartilhar um corpo
// existente por contagem de referências. As duas funções abaixo cobrem o que falta
// ao cliente do template, sem alterá-lo.

/**
 * Troca o corpo padrão criado pelo Handle<T> pelo corpo construído com os valores do cliente.
 * Entradas: pImpl (ponteiro para o corpo, herdado de Handle<T>) e novo (corpo alocado com new,
 *           ainda sem referências; pode ser de uma classe derivada de T).
 * Saída: nenhuma (o corpo padrão é liberado e o novo passa a ter uma referência).
 */
template <class T, class U>
void trocarCorpo(T*& pImpl, U* novo) {
    pImpl->detach();
    pImpl = novo;
    pImpl->attach();
}

/**
 * Copy-on-write: antes de alterar o corpo, o handle que o divide com outros handles passa
 * a ter um corpo só seu. Mantém a semântica de valor das classes que têm métodos de alteração.
 * Entrada: pImpl (ponteiro para o corpo, herdado de Handle<T>; T precisa de construtor de cópia).
 * Saída: nenhuma (se o corpo era compartilhado, pImpl passa a apontar para uma cópia só deste handle).
 */
template <class T>
void separarCorpo(T*& pImpl) {
    if (pImpl->refCount() > 1) {
        T* copia = new T(*pImpl);
        copia->attach();
        pImpl->detach();
        pImpl = copia;
    }
}

#endif
