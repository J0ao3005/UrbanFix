#ifndef URBANFIX_MAPEADORES_SQL_H
#define URBANFIX_MAPEADORES_SQL_H

/**
 * \file mapeadores_sql.h
 * \brief DATA MAPPERS em SQLite: um por tabela, todos sobre a mesma base genérica.
 *
 * O padrão Data Mapper separa os objetos da aplicação do banco: os registros não sabem
 * se gravar, e o SQL fica só aqui. A classe base MapeadorSql<R> escreve o SQL de
 * inserção, atualização, listagem e remoção a partir da lista de colunas; cada mapeador
 * concreto só diz quais são as colunas e como passar o registro para a linha e de volta.
 */

#include <string>
#include <vector>

#include <QSqlQuery>
#include <QVariant>

#include "conexao_banco.h"
#include "i_acesso_dados.h"

/**
 * \brief Base dos Data Mappers: gera e executa o SQL de uma tabela.
 * \tparam R registro da tabela.
 */
template <class R>
class MapeadorSql : public IMapeador<R> {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~MapeadorSql() {}

    /** \copydoc IMapeador::inserir */
    virtual bool inserir(const R& registro) {
        std::string sql = "INSERT INTO " + tabela_ + " (" + lista(colunas_) + ") VALUES (";
        for (size_t i = 0; i < colunas_.size(); ++i) sql += (i ? ", ?" : "?");
        sql += ")";

        QSqlQuery q(ConexaoBanco::instancia().banco());
        if (!q.prepare(QString::fromStdString(sql))) return false;
        const std::vector<QVariant> v = valores(registro);
        for (size_t i = 0; i < v.size(); ++i) q.addBindValue(v[i]);
        return q.exec();
    }

    /** \copydoc IMapeador::atualizar */
    virtual bool atualizar(const R& registro) {
        const std::vector<QVariant> v = valores(registro);
        QSqlQuery q(ConexaoBanco::instancia().banco());

        if (numChave_ == colunas_.size()) {
            // tabela só de chave (alertas): não há o que regravar; basta existir
            std::string sql = "SELECT COUNT(*) FROM " + tabela_ + " WHERE " + condicaoChave();
            if (!q.prepare(QString::fromStdString(sql))) return false;
            for (size_t i = 0; i < numChave_; ++i) q.addBindValue(v[i]);
            return q.exec() && q.next() && q.value(0).toInt() > 0;
        }

        std::string sql = "UPDATE " + tabela_ + " SET ";
        for (size_t i = numChave_; i < colunas_.size(); ++i)
            sql += (i > numChave_ ? ", " : "") + colunas_[i] + " = ?";
        sql += " WHERE " + condicaoChave();
        if (!q.prepare(QString::fromStdString(sql))) return false;
        for (size_t i = numChave_; i < v.size(); ++i) q.addBindValue(v[i]);  // colunas comuns
        for (size_t i = 0; i < numChave_; ++i) q.addBindValue(v[i]);         // chave
        return q.exec() && q.numRowsAffected() > 0;
    }

    /** \copydoc IMapeador::listar */
    virtual std::vector<R> listar() const {
        std::vector<R> lidos;
        std::vector<std::string> chave(colunas_.begin(), colunas_.begin() + numChave_);
        const std::string sql = "SELECT " + lista(colunas_) + " FROM " + tabela_ +
                                " ORDER BY " + lista(chave);
        QSqlQuery q(ConexaoBanco::instancia().banco());
        if (!q.exec(QString::fromStdString(sql))) return lidos;
        while (q.next()) lidos.push_back(daLinha(q));
        return lidos;
    }

    /** \copydoc IMapeador::removerTodos */
    virtual void removerTodos() { ConexaoBanco::instancia().executar("DELETE FROM " + tabela_); }

protected:
    /**
     * Entradas:
     *   tabela   - nome da tabela
     *   colunas  - colunas, começando pelas da chave primária
     *   numChave - quantas das primeiras colunas formam a chave
     */
    MapeadorSql(const std::string& tabela, const std::vector<std::string>& colunas, size_t numChave)
        : IMapeador<R>(), tabela_(tabela), colunas_(colunas), numChave_(numChave) {}

    /** Entrada: registro. Saída: valores na ordem das colunas. */
    virtual std::vector<QVariant> valores(const R& registro) const = 0;

    /** Entrada: consulta posicionada numa linha (colunas na ordem declarada). Saída: registro. */
    virtual R daLinha(const QSqlQuery& linha) const = 0;

    /** Entrada: valor lido. Saída: o texto em std::string. */
    static std::string texto(const QVariant& v) { return v.toString().toStdString(); }

    /** Entrada: texto. Saída: valor para gravar. */
    static QVariant valor(const std::string& s) { return QVariant(QString::fromStdString(s)); }

private:
    /** Entrada: nomes. Saída: "a, b, c". */
    static std::string lista(const std::vector<std::string>& nomes) {
        std::string s;
        for (size_t i = 0; i < nomes.size(); ++i) s += (i ? ", " : "") + nomes[i];
        return s;
    }

    /** Saída: "k1 = ? AND k2 = ?" para as colunas da chave. */
    std::string condicaoChave() const {
        std::string s;
        for (size_t i = 0; i < numChave_; ++i) s += (i ? " AND " : "") + colunas_[i] + " = ?";
        return s;
    }

    std::string tabela_;                ///< nome da tabela
    std::vector<std::string> colunas_;  ///< colunas (chave primeiro)
    size_t numChave_;                   ///< colunas da chave primária
};

/** \brief Data Mapper da tabela "usuarios". */
class MapeadorUsuarios : public MapeadorSql<RegistroUsuario> {
public:
    /** Entradas: nenhuma. Saída: nenhuma. */
    MapeadorUsuarios();
protected:
    /** \copydoc MapeadorSql::valores */
    virtual std::vector<QVariant> valores(const RegistroUsuario& r) const;
    /** \copydoc MapeadorSql::daLinha */
    virtual RegistroUsuario daLinha(const QSqlQuery& linha) const;
};

/** \brief Data Mapper da tabela "ocorrencias". */
class MapeadorOcorrencias : public MapeadorSql<RegistroOcorrencia> {
public:
    /** Entradas: nenhuma. Saída: nenhuma. */
    MapeadorOcorrencias();
protected:
    /** \copydoc MapeadorSql::valores */
    virtual std::vector<QVariant> valores(const RegistroOcorrencia& r) const;
    /** \copydoc MapeadorSql::daLinha */
    virtual RegistroOcorrencia daLinha(const QSqlQuery& linha) const;
};

/** \brief Data Mapper da tabela "execucoes". */
class MapeadorExecucoes : public MapeadorSql<RegistroExecucao> {
public:
    /** Entradas: nenhuma. Saída: nenhuma. */
    MapeadorExecucoes();
protected:
    /** \copydoc MapeadorSql::valores */
    virtual std::vector<QVariant> valores(const RegistroExecucao& r) const;
    /** \copydoc MapeadorSql::daLinha */
    virtual RegistroExecucao daLinha(const QSqlQuery& linha) const;
};

/** \brief Data Mapper da tabela "pendencias_sla". */
class MapeadorPendencias : public MapeadorSql<RegistroPendencia> {
public:
    /** Entradas: nenhuma. Saída: nenhuma. */
    MapeadorPendencias();
protected:
    /** \copydoc MapeadorSql::valores */
    virtual std::vector<QVariant> valores(const RegistroPendencia& r) const;
    /** \copydoc MapeadorSql::daLinha */
    virtual RegistroPendencia daLinha(const QSqlQuery& linha) const;
};

/** \brief Data Mapper da tabela "alertas". */
class MapeadorAlertas : public MapeadorSql<RegistroAlerta> {
public:
    /** Entradas: nenhuma. Saída: nenhuma. */
    MapeadorAlertas();
protected:
    /** \copydoc MapeadorSql::valores */
    virtual std::vector<QVariant> valores(const RegistroAlerta& r) const;
    /** \copydoc MapeadorSql::daLinha */
    virtual RegistroAlerta daLinha(const QSqlQuery& linha) const;
};

#endif // URBANFIX_MAPEADORES_SQL_H
