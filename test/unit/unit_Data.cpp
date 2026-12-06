#undef NDEBUG
#include <cassert>
#include <ctime>

#include "unit_Data.h"
#include "cenario_teste.h"
#include "../../src/data.h"

void unit_Data_constructor(void) {
    Data nula;
    assert(nula.year() == 0 && nula.month() == 0 && nula.day() == 0);
    Data d(2026, 10, 13);
    assert(d.year() == 2026 && d.month() == 10 && d.day() == 13);
    Data invalida(2026, 13, 40);  // o construtor não valida
    assert(invalida.month() == 13 && !invalida.valid());
}

void unit_Data_copyConstructor(void) {
    Data original(2026, 10, 13);
    Data copia(original);
    assert(copia == original);
    original = Data(2000, 1, 1);
    assert(copia == Data(2026, 10, 13));  // cópia profunda: independente do original
}

void unit_Data_operatorAssign(void) {
    Data d(2026, 10, 13);
    Data a;
    a = d;
    assert(a == d);
    Data& mesma = a;
    a = mesma;  // auto-atribuição
    assert(a == d);
    Data b, c;
    b = c = d;  // encadeamento devolve referência
    assert(b == d && c == d);
}

void unit_Data_destructor(void) {
    Data* d = new Data(2026, 10, 13);
    delete d;  // não há recursos alocados: só não pode falhar
    { Data local(2026, 1, 1); }
}

void unit_Data_year(void) {
    assert(Data(2026, 10, 13).year() == 2026);
    assert(Data().year() == 0);
}

void unit_Data_month(void) {
    assert(Data(2026, 10, 13).month() == 10);
    assert(Data(2026, 1, 13).month() == 1);
}

void unit_Data_day(void) {
    assert(Data(2026, 10, 13).day() == 13);
    assert(Data(2026, 10, 31).day() == 31);
}

void unit_Data_valid(void) {
    assert(Data(2026, 10, 13).valid());
    assert(Data(2024, 2, 29).valid() && !Data(2026, 2, 29).valid());  // bissexto
    assert(Data(2000, 2, 29).valid() && !Data(1900, 2, 29).valid());  // regra dos 100/400
    assert(!Data(2026, 13, 1).valid() && !Data(2026, 0, 1).valid());
    assert(!Data(2026, 4, 31).valid() && !Data(2026, 1, 0).valid());
    assert(!Data(1899, 12, 31).valid() && !Data(3000, 1, 1).valid());
    assert(!Data().valid());
}

void unit_Data_isNull(void) {
    assert(Data().isNull());
    assert(!Data(2026, 10, 13).isNull());
    assert(!Data(0, 0, 1).isNull());
}

void unit_Data_key(void) {
    assert(Data(2026, 10, 13).key() == 20261013);
    assert(Data().key() == 0);
    assert(Data(2026, 1, 2).key() < Data(2026, 2, 1).key());
}

void unit_Data_toDays(void) {
    assert(Data(1970, 1, 1).toDays() == 0);
    assert(Data(1970, 1, 2).toDays() == 1);
    assert(Data(1969, 12, 31).toDays() == -1);
    assert(Data(2026, 3, 1).toDays() - Data(2026, 2, 28).toDays() == 1);
    assert(Data(2024, 3, 1).toDays() - Data(2024, 2, 28).toDays() == 2);  // 29/02
}

void unit_Data_toString(void) {
    assert(Data(2026, 10, 13).toString() == "13/10/2026");
    assert(Data(2026, 1, 5).toString() == "05/01/2026");
    assert(Data().toString() == "00/00/0000");
}

void unit_Data_operatorEqual(void) {
    assert(Data(2026, 10, 13) == Data(2026, 10, 13));
    assert(!(Data(2026, 10, 13) == Data(2026, 10, 14)));
}

void unit_Data_operatorNotEqual(void) {
    assert(Data(2026, 10, 13) != Data(2026, 11, 13));
    assert(!(Data(2026, 10, 13) != Data(2026, 10, 13)));
}

void unit_Data_operatorLess(void) {
    assert(Data(2026, 10, 12) < Data(2026, 10, 13));
    assert(Data(2025, 12, 31) < Data(2026, 1, 1));
    assert(!(Data(2026, 10, 13) < Data(2026, 10, 13)));
}

void unit_Data_operatorLessEqual(void) {
    assert(Data(2026, 10, 13) <= Data(2026, 10, 13));
    assert(Data(2026, 10, 12) <= Data(2026, 10, 13));
    assert(!(Data(2026, 10, 14) <= Data(2026, 10, 13)));
}

void unit_Data_today(void) {
    Data hoje = Data::today();
    assert(hoje.valid());
    assert(Data(2026, 1, 1) <= hoje);
}

void unit_Data_daysInMonth(void) {
    assert(Data::daysInMonth(2026, 1) == 31 && Data::daysInMonth(2026, 4) == 30);
    assert(Data::daysInMonth(2026, 2) == 28 && Data::daysInMonth(2024, 2) == 29);
    assert(Data::daysInMonth(2026, 0) == 0 && Data::daysInMonth(2026, 13) == 0);
}

void unit_Data_validTime(void) {
    assert(Data::validTime("00:00") && Data::validTime("23:59") && Data::validTime("10:15"));
    assert(!Data::validTime("24:00") && !Data::validTime("23:60"));
    assert(!Data::validTime("9:15") && !Data::validTime("") && !Data::validTime("10h15"));
}

void unit_Data_timeToMinutes(void) {
    assert(Data::timeToMinutes("00:00") == 0);
    assert(Data::timeToMinutes("10:15") == 615);
    assert(Data::timeToMinutes("23:59") == 23 * 60 + 59);
    assert(Data::timeToMinutes("ab:cd") == -1 && Data::timeToMinutes("10:1") == -1);
}

void unit_Data_timestamp(void) {
    assert(Data::timestamp(Data(1970, 1, 1), "00:00") == 0);
    assert(Data::timestamp(Data(1970, 1, 2), "01:00") == 86400 + 3600);
    std::time_t abertura = Data::timestamp(Data(2026, 10, 13), "10:15");
    std::time_t reparo = Data::timestamp(Data(2026, 10, 13), "14:15");
    assert(reparo - abertura == 4 * 3600);  // CT-01 de "Registrar execução de OS": 240 min
    assert(Data::timestamp(Data(), "10:00") == -1 && Data::timestamp(Data(2026, 10, 13), "xx") == -1);
}

void unit_Data_now(void) {
    std::time_t agora = Data::now();
    assert(agora > Data::timestamp(Data(2026, 1, 1), "00:00"));
    std::time_t inicioHoje = Data::timestamp(Data::today(), "00:00");
    assert(agora >= inicioHoje && agora < inicioHoje + 86400 + 60);  // mesma escala de timestamp()
}

void run_unit_tests_Data(void) {
    unit_Data_constructor();
    unit_Data_copyConstructor();
    unit_Data_operatorAssign();
    unit_Data_destructor();
    unit_Data_year();
    unit_Data_month();
    unit_Data_day();
    unit_Data_valid();
    unit_Data_isNull();
    unit_Data_key();
    unit_Data_toDays();
    unit_Data_toString();
    unit_Data_operatorEqual();
    unit_Data_operatorNotEqual();
    unit_Data_operatorLess();
    unit_Data_operatorLessEqual();
    unit_Data_today();
    unit_Data_daysInMonth();
    unit_Data_validTime();
    unit_Data_timeToMinutes();
    unit_Data_timestamp();
    unit_Data_now();
    aprovado("Data", 22);
}
