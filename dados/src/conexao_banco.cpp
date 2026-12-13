/**
 * \file conexao_banco.cpp
 * \brief Implementação do singleton ConexaoBanco e do esquema do banco SQLite.
 */

#include "conexao_banco.h"

#include <QSqlError>
#include <QSqlQuery>

namespace {

/// Nome da conexão no registro de conexões do Qt.
const char* const NOME_CONEXAO = "urbanfix";

/// Esquema do banco. As chaves estrangeiras documentam as relações do modelo; a
/// integridade é garantida pela camada de negócio (que valida antes de gravar).
const char* const ESQUEMA[] = {
    "CREATE TABLE IF NOT EXISTS usuarios ("
    " id INTEGER PRIMARY KEY,"
    " nome TEXT NOT NULL,"
    " nascimento TEXT,"
    " vinculo TEXT,"
    " papel TEXT NOT NULL,"
    " id_equipe INTEGER NOT NULL DEFAULT 0)",

    "CREATE TABLE IF NOT EXISTS ocorrencias ("
    " id INTEGER PRIMARY KEY,"
    " id_cidadao INTEGER NOT NULL REFERENCES usuarios(id),"
    " titulo TEXT NOT NULL,"
    " data TEXT,"
    " horario TEXT,"
    " local TEXT,"
    " foto TEXT,"
    " categoria TEXT,"
    " porte TEXT,"
    " id_equipe INTEGER NOT NULL,"
    " situacao TEXT NOT NULL)",

    "CREATE TABLE IF NOT EXISTS execucoes ("
    " id_ocorrencia INTEGER PRIMARY KEY REFERENCES ocorrencias(id),"
    " situacao TEXT NOT NULL,"
    " foto TEXT,"
    " data TEXT,"
    " horario TEXT,"
    " id_equipe INTEGER NOT NULL DEFAULT 0,"
    " registrada_em INTEGER NOT NULL DEFAULT 0)",

    "CREATE TABLE IF NOT EXISTS pendencias_sla ("
    " id INTEGER PRIMARY KEY,"
    " id_ocorrencia INTEGER NOT NULL,"
    " id_equipe INTEGER NOT NULL,"
    " estado TEXT NOT NULL)",

    "CREATE TABLE IF NOT EXISTS alertas ("
    " id_destinatario INTEGER NOT NULL REFERENCES usuarios(id),"
    " id_pendencia INTEGER NOT NULL REFERENCES pendencias_sla(id),"
    " PRIMARY KEY (id_destinatario, id_pendencia))"
};

}  // namespace

ConexaoBanco& ConexaoBanco::instancia() {
    static ConexaoBanco unica;
    return unica;
}

ConexaoBanco::ConexaoBanco() : caminho_(), usos_(0), ultimoErro_() {}

// Os objetos de dados devolvem a conexão antes do fim do programa; se algum esqueceu,
// o banco é fechado aqui.
ConexaoBanco::~ConexaoBanco() {
    if (usos_ > 0) fechar();
}

bool ConexaoBanco::abrir(const std::string& caminho) {
    if (usos_ > 0) {
        if (caminho != caminho_) {
            ultimoErro_ = "banco já aberto em outro arquivo: " + caminho_;
            return false;
        }
        ++usos_;
        return true;
    }

    {
        QSqlDatabase db = QSqlDatabase::contains(NOME_CONEXAO)
                              ? QSqlDatabase::database(NOME_CONEXAO, false)
                              : QSqlDatabase::addDatabase("QSQLITE", NOME_CONEXAO);
        db.setDatabaseName(QString::fromStdString(caminho));
        if (!db.open()) {
            ultimoErro_ = db.lastError().text().toStdString();
        }
    }
    if (!QSqlDatabase::database(NOME_CONEXAO, false).isOpen()) {
        QSqlDatabase::removeDatabase(NOME_CONEXAO);
        return false;
    }

    caminho_ = caminho;
    usos_ = 1;
    if (!criarEsquema()) {
        fechar();
        return false;
    }
    return true;
}

void ConexaoBanco::liberar() {
    if (usos_ == 0) return;
    if (--usos_ == 0) fechar();
}

bool ConexaoBanco::aberta() const { return usos_ > 0; }

std::string ConexaoBanco::caminho() const { return caminho_; }

QSqlDatabase ConexaoBanco::banco() const {
    if (usos_ == 0) return QSqlDatabase();
    return QSqlDatabase::database(NOME_CONEXAO, false);
}

bool ConexaoBanco::executar(const std::string& sql) {
    if (usos_ == 0) {
        ultimoErro_ = "banco fechado";
        return false;
    }
    QSqlQuery consulta(banco());
    if (!consulta.exec(QString::fromStdString(sql))) {
        ultimoErro_ = consulta.lastError().text().toStdString();
        return false;
    }
    return true;
}

std::string ConexaoBanco::ultimoErro() const { return ultimoErro_; }

bool ConexaoBanco::criarEsquema() {
    const int total = static_cast<int>(sizeof(ESQUEMA) / sizeof(ESQUEMA[0]));
    for (int i = 0; i < total; ++i) {
        if (!executar(ESQUEMA[i])) return false;
    }
    return true;
}

// Fecha a conexão. As consultas (QSqlQuery) já saíram de escopo, então o Qt pode
// remover a conexão sem aviso.
void ConexaoBanco::fechar() {
    {
        QSqlDatabase db = QSqlDatabase::database(NOME_CONEXAO, false);
        if (db.isOpen()) db.close();
    }
    QSqlDatabase::removeDatabase(NOME_CONEXAO);
    caminho_.clear();
    usos_ = 0;
}
