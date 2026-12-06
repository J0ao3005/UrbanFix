#undef NDEBUG
#include <cassert>
#include <stdexcept>
#include <string>

#include "unit_Colecao.h"
#include "cenario_teste.h"
#include "../../src/colecao.h"
#include "../../src/constantes.h"
#include "../../src/ocorrencia.h"

namespace {
/** Saída: coleção com 0, 10, 20, ..., 90. */
Colecao<int> dezenas() {
    Colecao<int> c;
    for (int i = 0; i < 10; ++i) c.add(i * 10);
    return c;
}
}  // namespace

void unit_Colecao_constructor(void) {
    Colecao<int> vazia;
    assert(vazia.size() == 0 && vazia.empty());
    Colecao<Ocorrencia> ocorrencias;  // também funciona com as entidades do domínio
    assert(ocorrencias.empty());
}

void unit_Colecao_copyConstructor(void) {
    Colecao<int> original = dezenas();
    Colecao<int> copia(original);
    assert(copia.size() == 10 && copia.at(9) == 90);
    copia.set(1, 999);
    assert(original.at(1) == 10 && copia.at(1) == 999);  // cópia profunda
}

void unit_Colecao_operatorAssign(void) {
    Colecao<int> original = dezenas();
    Colecao<int> a;
    a.add(1);
    a = original;
    assert(a.size() == 10);
    a.set(2, 777);
    assert(original.at(2) == 20);  // cópia profunda
    Colecao<int>& mesma = a;
    a = mesma;
    assert(a.size() == 10 && a.at(2) == 777);
}

void unit_Colecao_destructor(void) {
    Colecao<std::string>* c = new Colecao<std::string>();
    c->add("a");
    c->add("b");
    delete c;  // o vector destrói os itens
}

void unit_Colecao_add(void) {
    Colecao<std::string> c;
    c.add("a");
    c.add("b");
    assert(c.size() == 2 && c.at(0) == "a" && c.at(1) == "b");  // mantém a ordem
    std::string item = "c";
    c.add(item);
    item = "x";
    assert(c.at(2) == "c");  // guarda uma cópia
}

void unit_Colecao_set(void) {
    Colecao<int> c = dezenas();
    c.set(0, 5);
    assert(c.at(0) == 5 && c.size() == 10);
    bool lancou = false;
    try { c.set(-1, 0); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
    lancou = false;
    try { c.set(10, 0); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
}

void unit_Colecao_at(void) {
    Colecao<int> c = dezenas();
    assert(c.at(0) == 0 && c.at(9) == 90);
    bool lancou = false;
    try { c.at(10); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
    lancou = false;
    try { Colecao<int>().at(0); } catch (const std::out_of_range&) { lancou = true; }
    assert(lancou);
}

void unit_Colecao_iterator(void) {
    Colecao<int> c = dezenas();
    Iterador<int> it = c.iterator();
    int soma = 0, n = 0;
    while (it.hasNext()) {
        soma += it.next();
        ++n;
    }
    assert(n == 10 && soma == 450);
    assert(!Colecao<int>().iterator().hasNext());
}

void unit_Colecao_size(void) {
    Colecao<int> c;
    assert(c.size() == 0);
    c.add(1);
    assert(c.size() == 1);
    assert(dezenas().size() == 10);
}

void unit_Colecao_empty(void) {
    Colecao<int> c;
    assert(c.empty());
    c.add(1);
    assert(!c.empty());
}

void run_unit_tests_Colecao(void) {
    unit_Colecao_constructor();
    unit_Colecao_copyConstructor();
    unit_Colecao_operatorAssign();
    unit_Colecao_destructor();
    unit_Colecao_add();
    unit_Colecao_set();
    unit_Colecao_at();
    unit_Colecao_iterator();
    unit_Colecao_size();
    unit_Colecao_empty();
    aprovado("Colecao", 10);
}
