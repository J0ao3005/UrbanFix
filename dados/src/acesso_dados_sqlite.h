#ifndef URBANFIX_ACESSO_DADOS_SQLITE_H
#define URBANFIX_ACESSO_DADOS_SQLITE_H

/**
 * \file acesso_dados_sqlite.h
 * \brief Implementação de IAcessoDados com SQLite (só existe dentro da DLL UrbanFixDados).
 */

#include <string>

#include "i_acesso_dados.h"
#include "mapeadores_sql.h"

/**
 * \brief Acesso a dados em SQLite: abre o banco pelo singleton ConexaoBanco e reúne os
 * cinco Data Mappers.
 */
class AcessoDadosSqlite : public IAcessoDados {
public:
    /**
     * Abre (ou reaproveita) o banco e cria as tabelas que faltam.
     * Entrada: arquivo SQLite ou ":memory:". Saída: nenhuma (veja pronto()).
     */
    explicit AcessoDadosSqlite(const std::string& caminho);

    /** Devolve o uso da conexão (o banco fecha com o último). Entradas: nenhuma. Saída: nenhuma. */
    virtual ~AcessoDadosSqlite();

    /** \copydoc IAcessoDados::pronto */
    virtual bool pronto() const;
    /** \copydoc IAcessoDados::descricao */
    virtual std::string descricao() const;
    /** \copydoc IAcessoDados::usuarios */
    virtual IMapeador<RegistroUsuario>& usuarios();
    /** \copydoc IAcessoDados::ocorrencias */
    virtual IMapeador<RegistroOcorrencia>& ocorrencias();
    /** \copydoc IAcessoDados::execucoes */
    virtual IMapeador<RegistroExecucao>& execucoes();
    /** \copydoc IAcessoDados::pendencias */
    virtual IMapeador<RegistroPendencia>& pendencias();
    /** \copydoc IAcessoDados::alertas */
    virtual IMapeador<RegistroAlerta>& alertas();
    /** \copydoc IAcessoDados::limparTudo */
    virtual void limparTudo();

private:
    bool pronto_;                      ///< o banco abriu neste objeto
    std::string caminho_;              ///< arquivo do banco
    MapeadorUsuarios usuarios_;        ///< Data Mapper de usuarios
    MapeadorOcorrencias ocorrencias_;  ///< Data Mapper de ocorrencias
    MapeadorExecucoes execucoes_;      ///< Data Mapper de execucoes
    MapeadorPendencias pendencias_;    ///< Data Mapper de pendencias_sla
    MapeadorAlertas alertas_;          ///< Data Mapper de alertas
};

#endif // URBANFIX_ACESSO_DADOS_SQLITE_H
