#undef NDEBUG
#include <cassert>

#include "unit_ExecucaoOS.h"
#include "cenario_teste.h"
#include "../../src/constantes.h"
#include "../../src/execucao_os.h"

namespace {
/** Saída: a execução do CT-01 de "Registrar execução de OS" (ocorrência 12, 14:15). */
ExecucaoOS reparo12() {
    return ExecucaoOS(12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg", Data(2026, 10, 13), "14:15");
}
}  // namespace

void unit_ExecucaoOS_constructor(void) {
    ExecucaoOS vazia;
    assert(vazia.occurrenceId() == 0 && vazia.status().empty() && vazia.proofPhoto().empty());
    assert(vazia.date().isNull() && vazia.time().empty() && vazia.teamId() == 0 && vazia.recordedAt() == 0);
    ExecucaoOS curta(12, SituacaoExecucao::CONCLUIDA, "reparo_12.jpg");  // data/hora = "agora"
    assert(curta.date().isNull() && curta.time().empty());
    ExecucaoOS e = reparo12();
    assert(e.teamId() == 0 && e.recordedAt() == 0);  // ainda não gravada
}

void unit_ExecucaoOS_copyConstructor(void) {
    ExecucaoOS original = reparo12();
    original.attach(2, 5000);
    ExecucaoOS copia(original);
    assert(copia.occurrenceId() == 12 && copia.status() == SituacaoExecucao::CONCLUIDA &&
           copia.proofPhoto() == "reparo_12.jpg" && copia.date() == Data(2026, 10, 13) &&
           copia.time() == "14:15" && copia.teamId() == 2 && copia.recordedAt() == 5000);
    original.attach(3, 1);
    assert(copia.teamId() == 2 && copia.recordedAt() == 5000);  // cópia profunda
}

void unit_ExecucaoOS_operatorAssign(void) {
    ExecucaoOS a;
    a = reparo12();
    assert(a.occurrenceId() == 12);
    ExecucaoOS& mesma = a;
    a = mesma;
    assert(a.proofPhoto() == "reparo_12.jpg");
}

void unit_ExecucaoOS_destructor(void) {
    ExecucaoOS* e = new ExecucaoOS(reparo12());
    delete e;
}

void unit_ExecucaoOS_occurrenceId(void) { assert(reparo12().occurrenceId() == 12); }

void unit_ExecucaoOS_status(void) {
    assert(reparo12().status() == SituacaoExecucao::CONCLUIDA);
    assert(ExecucaoOS(12, SituacaoExecucao::IMPEDIDA, "f.jpg").status() == SituacaoExecucao::IMPEDIDA);
}

void unit_ExecucaoOS_proofPhoto(void) { assert(reparo12().proofPhoto() == "reparo_12.jpg"); }

void unit_ExecucaoOS_date(void) { assert(reparo12().date() == Data(2026, 10, 13)); }

void unit_ExecucaoOS_time(void) { assert(reparo12().time() == "14:15"); }

void unit_ExecucaoOS_teamId(void) {
    ExecucaoOS e = reparo12();
    assert(e.teamId() == 0);
    e.attach(2, 1);
    assert(e.teamId() == 2);
}

void unit_ExecucaoOS_recordedAt(void) {
    ExecucaoOS e = reparo12();
    assert(e.recordedAt() == 0);
    std::time_t quando = Data::timestamp(Data(2026, 10, 13), "14:15");
    e.attach(2, quando);
    assert(e.recordedAt() == quando);
}

void unit_ExecucaoOS_attach(void) {
    ExecucaoOS e = reparo12();
    e.attach(2, 1000);
    assert(e.teamId() == 2 && e.recordedAt() == 1000);
    e.attach(3, 2000);  // um novo attach substitui
    assert(e.teamId() == 3 && e.recordedAt() == 2000);
    assert(e.occurrenceId() == 12 && e.status() == SituacaoExecucao::CONCLUIDA);  // o resto não muda
}

void run_unit_tests_ExecucaoOS(void) {
    unit_ExecucaoOS_constructor();
    unit_ExecucaoOS_copyConstructor();
    unit_ExecucaoOS_operatorAssign();
    unit_ExecucaoOS_destructor();
    unit_ExecucaoOS_occurrenceId();
    unit_ExecucaoOS_status();
    unit_ExecucaoOS_proofPhoto();
    unit_ExecucaoOS_date();
    unit_ExecucaoOS_time();
    unit_ExecucaoOS_teamId();
    unit_ExecucaoOS_recordedAt();
    unit_ExecucaoOS_attach();
    aprovado("ExecucaoOS", 12);
}
