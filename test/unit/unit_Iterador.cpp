#undef NDEBUG
#include <cassert>
#include <stdexcept>
#include <string>

#include "unit_Iterador.h"
#include "cenario_teste.h"
#include "../../src/colecao.h"

namespace {
/** Saída: coleção com "a" e "b". */
Colecao<std::string> ab() {
    Colecao<std::string> c;
    c.add("a");
    c.add("b");
    return c;
}
}  // namespace

void unit_Iterador_constructor(void) {
    Iterador<std::string> vazio;
    assert(!vazio.hasNext());  // sem coleção
    Colecao<std::string> c = ab();
    Iterador<std::string> it(&c);
    assert(it.hasNext() && it.next() == "a");  // começa no primeiro item
}

void unit_Iterador_copyConstructor(void) {
    Colecao<std::string> c = ab();
    Iterador<std::string> it = c.iterator();
    it.next();
    Iterador<std::string> copia(it);  // cópia rasa: mesma coleção e mesma posição
    assert(copia.next() == "b" && !copia.hasNext());
    assert(it.hasNext() && it.next() == "b");  // posições independentes
}

void unit_Iterador_operatorAssign(void) {
    Colecao<std::string> c = ab();
    Iterador<std::string> a;
    a = c.iterator();
    assert(a.next() == "a");
    Iterador<std::string>& mesmo = a;
    a = mesmo;
    assert(a.next() == "b");
}

void unit_Iterador_destructor(void) {
    Colecao<std::string> c = ab();
    {
        Iterador<std::string> it = c.iterator();
        it.next();
    }
    assert(c.size() == 2 && c.at(0) == "a");  // o Iterador não destrói a Colecao
}

void unit_Iterador_hasNext(void) {
    Colecao<std::string> c = ab();
    Iterador<std::string> it = c.iterator();
    assert(it.hasNext());
    it.next();
    assert(it.hasNext());
    it.next();
    assert(!it.hasNext());
}

void unit_Iterador_next(void) {
    Colecao<std::string> c = ab();
    Iterador<std::string> it = c.iterator();
    assert(it.next() == "a" && it.next() == "b");
    bool lancou = false;
    try { it.next(); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
    lancou = false;
    Iterador<std::string> vazio;
    try { vazio.next(); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
}

void run_unit_tests_Iterador(void) {
    unit_Iterador_constructor();
    unit_Iterador_copyConstructor();
    unit_Iterador_operatorAssign();
    unit_Iterador_destructor();
    unit_Iterador_hasNext();
    unit_Iterador_next();
    aprovado("Iterador", 6);
}
