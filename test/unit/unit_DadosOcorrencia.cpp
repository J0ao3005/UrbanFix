#undef NDEBUG
#include <cassert>
#include <ctime>

#include "unit_DadosOcorrencia.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/dados_ocorrencia.h"

namespace {
/** Saída: os dados do CT-01 de "Cadastrar ocorrência urbana". */
DadosOcorrencia buraco() {
    return DadosOcorrencia("Buraco na via", Data(2026, 10, 13), "10:15", "Rua Treze, 23 (-20.3982, -43.5137)",
                           "buraco.jpg", "Pavimentacao", Porte::PESADO, 2);
}
}  // namespace

void unit_DadosOcorrencia_constructor(void) {
    DadosOcorrencia vazio;
    assert(vazio.title().empty() && vazio.date().isNull() && vazio.startTime().empty());
    assert(vazio.place().empty() && vazio.photo().empty() && vazio.category().empty());
    assert(vazio.weight().empty() && vazio.teamId() == 0);
    DadosOcorrencia d = buraco();
    assert(d.title() == "Buraco na via" && d.teamId() == 2);
}

void unit_DadosOcorrencia_copyConstructor(void) {
    DadosOcorrencia original = buraco();
    DadosOcorrencia copia(original);
    assert(copia.title() == original.title() && copia.date() == original.date() &&
           copia.startTime() == original.startTime() && copia.place() == original.place() &&
           copia.photo() == original.photo() && copia.category() == original.category() &&
           copia.weight() == original.weight() && copia.teamId() == original.teamId());
    original = DadosOcorrencia();
    assert(copia.photo() == "buraco.jpg");  // cópia profunda
}

void unit_DadosOcorrencia_operatorAssign(void) {
    DadosOcorrencia a;
    a = buraco();
    assert(a.place() == "Rua Treze, 23 (-20.3982, -43.5137)");
    DadosOcorrencia& mesma = a;
    a = mesma;
    assert(a.weight() == Porte::PESADO);
}

void unit_DadosOcorrencia_destructor(void) {
    DadosOcorrencia* d = new DadosOcorrencia(buraco());
    delete d;
}

void unit_DadosOcorrencia_title(void) { assert(buraco().title() == "Buraco na via"); }

void unit_DadosOcorrencia_date(void) { assert(buraco().date() == Data(2026, 10, 13)); }

void unit_DadosOcorrencia_startTime(void) { assert(buraco().startTime() == "10:15"); }

void unit_DadosOcorrencia_place(void) { assert(buraco().place() == "Rua Treze, 23 (-20.3982, -43.5137)"); }

void unit_DadosOcorrencia_photo(void) { assert(buraco().photo() == "buraco.jpg"); }

void unit_DadosOcorrencia_category(void) { assert(buraco().category() == "Pavimentacao"); }

void unit_DadosOcorrencia_weight(void) { assert(buraco().weight() == Porte::PESADO); }

void unit_DadosOcorrencia_teamId(void) { assert(buraco().teamId() == 2); }

void unit_DadosOcorrencia_validStartTime(void) {
    assert(buraco().validStartTime());
    DadosOcorrencia invalida("T", Data(2026, 10, 13), "25:00", "R", "f.jpg", "Limpeza", Porte::LEVE, 2);
    assert(!invalida.validStartTime());
    assert(!DadosOcorrencia().validStartTime());
}

void unit_DadosOcorrencia_limitTime(void) {
    DadosOcorrencia d = buraco();
    std::time_t abertura = 0, prazo = 0;
    assert(d.limitTime(0, abertura) && abertura == Data::timestamp(Data(2026, 10, 13), "10:15"));
    assert(d.limitTime(Sla::HORAS, prazo) && prazo - abertura == 48 * 3600);
    std::time_t intacto = 123;
    assert(!d.limitTime(-1, intacto) && intacto == 123);                   // sla negativo
    assert(!DadosOcorrencia().limitTime(48, intacto) && intacto == 123);   // data/horário inválidos
}

void run_unit_tests_DadosOcorrencia(void) {
    unit_DadosOcorrencia_constructor();
    unit_DadosOcorrencia_copyConstructor();
    unit_DadosOcorrencia_operatorAssign();
    unit_DadosOcorrencia_destructor();
    unit_DadosOcorrencia_title();
    unit_DadosOcorrencia_date();
    unit_DadosOcorrencia_startTime();
    unit_DadosOcorrencia_place();
    unit_DadosOcorrencia_photo();
    unit_DadosOcorrencia_category();
    unit_DadosOcorrencia_weight();
    unit_DadosOcorrencia_teamId();
    unit_DadosOcorrencia_validStartTime();
    unit_DadosOcorrencia_limitTime();
    aprovado("DadosOcorrencia", 14);
}
