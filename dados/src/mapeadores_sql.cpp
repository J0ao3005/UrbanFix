/**
 * \file mapeadores_sql.cpp
 * \brief Colunas e conversões registro <-> linha de cada Data Mapper.
 */

#include "mapeadores_sql.h"

namespace {

/** Entrada: nomes separados por vírgula. Saída: vetor com os nomes. */
std::vector<std::string> colunas(const char* nomes) {
    std::vector<std::string> v;
    std::string atual;
    for (const char* p = nomes; ; ++p) {
        if (*p == ',' || *p == '\0') {
            v.push_back(atual);
            atual.clear();
            if (*p == '\0') break;
        } else if (*p != ' ') {
            atual += *p;
        }
    }
    return v;
}

}  // namespace

// ------------------------------------------------------------------ usuarios

MapeadorUsuarios::MapeadorUsuarios()
    : MapeadorSql<RegistroUsuario>("usuarios",
                                   colunas("id, nome, nascimento, vinculo, papel, id_equipe"), 1) {}

std::vector<QVariant> MapeadorUsuarios::valores(const RegistroUsuario& r) const {
    std::vector<QVariant> v;
    v.push_back(QVariant(r.id));
    v.push_back(valor(r.nome));
    v.push_back(valor(r.nascimento));
    v.push_back(valor(r.vinculo));
    v.push_back(valor(r.papel));
    v.push_back(QVariant(r.idEquipe));
    return v;
}

RegistroUsuario MapeadorUsuarios::daLinha(const QSqlQuery& q) const {
    RegistroUsuario r;
    r.id = q.value(0).toInt();
    r.nome = texto(q.value(1));
    r.nascimento = texto(q.value(2));
    r.vinculo = texto(q.value(3));
    r.papel = texto(q.value(4));
    r.idEquipe = q.value(5).toInt();
    return r;
}

// ------------------------------------------------------------------ ocorrencias

MapeadorOcorrencias::MapeadorOcorrencias()
    : MapeadorSql<RegistroOcorrencia>(
          "ocorrencias",
          colunas("id, id_cidadao, titulo, data, horario, local, foto, categoria, porte, "
                  "id_equipe, situacao"),
          1) {}

std::vector<QVariant> MapeadorOcorrencias::valores(const RegistroOcorrencia& r) const {
    std::vector<QVariant> v;
    v.push_back(QVariant(r.id));
    v.push_back(QVariant(r.idCidadao));
    v.push_back(valor(r.titulo));
    v.push_back(valor(r.data));
    v.push_back(valor(r.horario));
    v.push_back(valor(r.local));
    v.push_back(valor(r.foto));
    v.push_back(valor(r.categoria));
    v.push_back(valor(r.porte));
    v.push_back(QVariant(r.idEquipe));
    v.push_back(valor(r.situacao));
    return v;
}

RegistroOcorrencia MapeadorOcorrencias::daLinha(const QSqlQuery& q) const {
    RegistroOcorrencia r;
    r.id = q.value(0).toInt();
    r.idCidadao = q.value(1).toInt();
    r.titulo = texto(q.value(2));
    r.data = texto(q.value(3));
    r.horario = texto(q.value(4));
    r.local = texto(q.value(5));
    r.foto = texto(q.value(6));
    r.categoria = texto(q.value(7));
    r.porte = texto(q.value(8));
    r.idEquipe = q.value(9).toInt();
    r.situacao = texto(q.value(10));
    return r;
}

// ------------------------------------------------------------------ execucoes

MapeadorExecucoes::MapeadorExecucoes()
    : MapeadorSql<RegistroExecucao>(
          "execucoes",
          colunas("id_ocorrencia, situacao, foto, data, horario, id_equipe, registrada_em"), 1) {}

std::vector<QVariant> MapeadorExecucoes::valores(const RegistroExecucao& r) const {
    std::vector<QVariant> v;
    v.push_back(QVariant(r.idOcorrencia));
    v.push_back(valor(r.situacao));
    v.push_back(valor(r.foto));
    v.push_back(valor(r.data));
    v.push_back(valor(r.horario));
    v.push_back(QVariant(r.idEquipe));
    v.push_back(QVariant(static_cast<qlonglong>(r.registradaEm)));
    return v;
}

RegistroExecucao MapeadorExecucoes::daLinha(const QSqlQuery& q) const {
    RegistroExecucao r;
    r.idOcorrencia = q.value(0).toInt();
    r.situacao = texto(q.value(1));
    r.foto = texto(q.value(2));
    r.data = texto(q.value(3));
    r.horario = texto(q.value(4));
    r.idEquipe = q.value(5).toInt();
    r.registradaEm = static_cast<long>(q.value(6).toLongLong());
    return r;
}

// ------------------------------------------------------------------ pendencias_sla

MapeadorPendencias::MapeadorPendencias()
    : MapeadorSql<RegistroPendencia>("pendencias_sla",
                                     colunas("id, id_ocorrencia, id_equipe, estado"), 1) {}

std::vector<QVariant> MapeadorPendencias::valores(const RegistroPendencia& r) const {
    std::vector<QVariant> v;
    v.push_back(QVariant(r.id));
    v.push_back(QVariant(r.idOcorrencia));
    v.push_back(QVariant(r.idEquipe));
    v.push_back(valor(r.estado));
    return v;
}

RegistroPendencia MapeadorPendencias::daLinha(const QSqlQuery& q) const {
    RegistroPendencia r;
    r.id = q.value(0).toInt();
    r.idOcorrencia = q.value(1).toInt();
    r.idEquipe = q.value(2).toInt();
    r.estado = texto(q.value(3));
    return r;
}

// ------------------------------------------------------------------ alertas

MapeadorAlertas::MapeadorAlertas()
    : MapeadorSql<RegistroAlerta>("alertas", colunas("id_destinatario, id_pendencia"), 2) {}

std::vector<QVariant> MapeadorAlertas::valores(const RegistroAlerta& r) const {
    std::vector<QVariant> v;
    v.push_back(QVariant(r.idDestinatario));
    v.push_back(QVariant(r.idPendencia));
    return v;
}

RegistroAlerta MapeadorAlertas::daLinha(const QSqlQuery& q) const {
    RegistroAlerta r;
    r.idDestinatario = q.value(0).toInt();
    r.idPendencia = q.value(1).toInt();
    return r;
}
