#ifndef URBANFIX_CONEXAO_BANCO_H
#define URBANFIX_CONEXAO_BANCO_H

/**
 * \file conexao_banco.h
 * \brief SINGLETON da conexão com o banco SQLite (componente UrbanFixDados).
 */

#include <string>

#include <QSqlDatabase>
#include <QString>

/**
 * \brief Única conexão do aplicativo com o banco de dados (padrão SINGLETON).
 *
 * Todos os Data Mappers usam a mesma conexão, obtida por ConexaoBanco::instancia().
 * A conexão conta quantos objetos a estão usando: abre no primeiro abrir() e fecha
 * no último liberar(). Enquanto estiver aberta, só aceita o mesmo arquivo.
 */
class ConexaoBanco {
public:
    /** Entradas: nenhuma. Saída: a instância única da conexão. */
    static ConexaoBanco& instancia();

    /**
     * Abre o banco (ou reaproveita a conexão já aberta no mesmo arquivo) e cria as tabelas
     * que faltarem.
     * Entrada: caminho do arquivo SQLite ou ":memory:".
     * Saída: true se o banco está pronto; false se não abriu ou se já está aberto em outro arquivo.
     */
    bool abrir(const std::string& caminho);

    /**
     * Devolve um uso da conexão; no último uso o banco é fechado.
     * Entradas: nenhuma. Saída: nenhuma.
     */
    void liberar();

    /** Entradas: nenhuma. Saída: true se o banco está aberto. */
    bool aberta() const;

    /** Entradas: nenhuma. Saída: arquivo em uso ("" se fechado). */
    std::string caminho() const;

    /** Entradas: nenhuma. Saída: a conexão do Qt (inválida se o banco estiver fechado). */
    QSqlDatabase banco() const;

    /**
     * Executa um comando SQL sem resultado (CREATE, DELETE...).
     * Entrada: comando. Saída: true se executou sem erro.
     */
    bool executar(const std::string& sql);

    /** Entradas: nenhuma. Saída: texto do último erro do banco ("" se não houve). */
    std::string ultimoErro() const;

private:
    ConexaoBanco();
    ~ConexaoBanco();
    ConexaoBanco(const ConexaoBanco&);             // cópia proibida (singleton)
    ConexaoBanco& operator=(const ConexaoBanco&);  // atribuição proibida (singleton)

    /** Cria as tabelas que ainda não existem. Saída: true se todas existem. */
    bool criarEsquema();

    /** Fecha e remove a conexão do Qt. */
    void fechar();

    std::string caminho_;      ///< arquivo aberto ("" se fechado)
    int usos_;                 ///< quantos objetos estão usando a conexão
    std::string ultimoErro_;   ///< mensagem do último erro
};

#endif // URBANFIX_CONEXAO_BANCO_H
