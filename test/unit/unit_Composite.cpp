#undef NDEBUG
#include <cassert>
#include <iostream>

#include "unit_Composite.h"
#include "cenario_teste.h"
#include "constantes.h"
#include "fabrica_urbanfix.h"
#include "repositorio.h"
#include "sistema_composto.h"
#include "sistema_equipe.h"

namespace {

/** Registra n ocorrências ativas da equipe direto no repositório. */
void ocorrencias(int idEquipe, int n) {
    IRepositorio& repo = repositorio();
    for (int i = 0; i < n; ++i)
        repo.addOccurrence(Ocorrencia(repo.newId(), 1,
                                      dadosOcorrencia("Rua A", Data(2026, 12, 10), Porte::LEVE, idEquipe),
                                      SituacaoOcorrencia::CONFIRMADA));
}

/** Árvore do exemplo: Pavimentação 3, Drenagem 2, Iluminação 4. */
struct Arvore {
    SistemaEquipe pavimentacao, drenagem, iluminacao;
    SistemaComposto infraestrutura, urbanfix;
    Arvore()
        : pavimentacao("Pavimentacao", 1), drenagem("Drenagem", 2), iluminacao("Iluminacao", 3),
          infraestrutura("Infraestrutura"), urbanfix("UrbanFix") {
        repositorio().clear();
        ocorrencias(1, 3);
        ocorrencias(2, 2);
        ocorrencias(3, 4);
        assert(infraestrutura.add(pavimentacao) && infraestrutura.add(drenagem));
        assert(urbanfix.add(infraestrutura) && urbanfix.add(iluminacao));
    }
};

}  // namespace

void unit_Composite_folha(void) {
    repositorio().clear();
    SistemaEquipe s("Drenagem", 2);
    assert(s.getName() == "Drenagem" && s.getValue() == 0);
    ocorrencias(2, 2);
    assert(s.getValue() == 2 && s.contem(s));
}

void unit_Composite_tresNiveis(void) {
    Arvore a;
    assert(a.infraestrutura.getValue() == 5);
    assert(a.urbanfix.getValue() == 9);
    // o cliente usa folha e composto do mesmo jeito, só pela interface
    const Sistema* todos[] = {&a.pavimentacao, &a.infraestrutura, &a.urbanfix};
    const int esperado[] = {3, 5, 9};
    for (int i = 0; i < 3; ++i) assert(todos[i]->getValue() == esperado[i]);
    assert(a.urbanfix.contem(a.drenagem) && !a.infraestrutura.contem(a.iluminacao));
    ocorrencias(1, 1);  // mudança na folha aparece em todos os níveis acima
    assert(a.infraestrutura.getValue() == 6 && a.urbanfix.getValue() == 10);
}

void unit_Composite_compostoVazio(void) {
    SistemaComposto s("Vazio");
    assert(s.size() == 0 && s.getValue() == 0 && s.getName() == "Vazio");
}

void unit_Composite_recusaCiclo(void) {
    SistemaComposto a("A"), b("B"), c("C");
    assert(a.add(b) && b.add(c));
    assert(!a.add(a));  // dentro de si mesmo
    assert(!c.add(a));  // indiretamente
    assert(!b.add(a));
    assert(c.size() == 0 && b.size() == 1);
}

void unit_Composite_recusaRepetido(void) {
    Arvore a;
    assert(!a.infraestrutura.add(a.drenagem));  // mesmo pai
    assert(!a.urbanfix.add(a.drenagem));        // já está em um nível abaixo
    SistemaComposto outro("Outro");
    assert(!outro.add(a.drenagem));             // já pertence a outro sistema
    assert(a.urbanfix.getValue() == 9);
}

void unit_Composite_remove(void) {
    Arvore a;
    assert(!a.urbanfix.remove(a.drenagem));  // não é filho direto
    assert(a.urbanfix.remove(a.infraestrutura));
    assert(a.urbanfix.getValue() == 4 && a.infraestrutura.getValue() == 5);
    assert(a.urbanfix.add(a.infraestrutura) && a.urbanfix.getValue() == 9);  // pode voltar
}

void unit_Composite_destruicaoEmQualquerOrdem(void) {
    repositorio().clear();
    ocorrencias(1, 2);
    SistemaComposto* pai = new SistemaComposto("Pai");
    SistemaComposto* meio = new SistemaComposto("Meio");
    SistemaEquipe* folha = new SistemaEquipe("Folha", 1);
    assert(pai->add(*meio) && meio->add(*folha));
    delete meio;  // do meio: sai do pai e libera a folha
    assert(pai->size() == 0 && pai->getValue() == 0);
    assert(pai->add(*folha) && pai->getValue() == 2);
    delete folha;  // a folha sai sozinha do pai
    assert(pai->size() == 0);
    delete pai;
}

void unit_Composite_fabrica(void) {
    repositorio().clear();
    ocorrencias(1, 1);
    FabricaUrbanFix f;
    ISistemaComposto& raiz = f.criarSistemaComposto("UrbanFix");  // raiz criada primeiro
    ISistemaComposto& meio = f.criarSistemaComposto("Infraestrutura");
    Sistema& folha = f.criarSistemaEquipe("Pavimentacao", 1);
    assert(raiz.add(meio) && meio.add(folha));
    assert(f.quantidadeObjetos() == 3 && raiz.getValue() == 1);
}  // a fábrica destrói os três

void run_unit_tests_Composite(void) {
    unit_Composite_folha();
    unit_Composite_tresNiveis();
    unit_Composite_compostoVazio();
    unit_Composite_recusaCiclo();
    unit_Composite_recusaRepetido();
    unit_Composite_remove();
    unit_Composite_destruicaoEmQualquerOrdem();
    unit_Composite_fabrica();
    repositorio().clear();
    std::cout << "  [ok] Composite (8 testes)" << std::endl;
}
