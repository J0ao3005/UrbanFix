#ifndef URBANFIX_ACESSO_DADOS_MEMORIA_H
#define URBANFIX_ACESSO_DADOS_MEMORIA_H

/**
 * \file acesso_dados_memoria.h
 * \brief Dublê de teste do componente de dados: IAcessoDados guardado em vetores.
 *
 * Os testes de negócio (unitários e BDD) não dependem do Qt nem do SQLite: injetam este
 * objeto no Repositorio e verificam o que foi gravado e relido. Ele se comporta como o
 * banco nas regras que importam para o negócio: chave primária única, atualização só de
 * chave existente e listagem em ordem de chave.
 */

#include <algorithm>
#include <utility>
#include <vector>

#include "i_acesso_dados.h"

/** Entrada: registro. Saída: chave primária (segundo campo 0 quando a chave é simples). */
inline std::pair<int, int> chaveDe(const RegistroUsuario& r) { return std::make_pair(r.id, 0); }
/** \copydoc chaveDe(const RegistroUsuario&) */
inline std::pair<int, int> chaveDe(const RegistroOcorrencia& r) { return std::make_pair(r.id, 0); }
/** \copydoc chaveDe(const RegistroUsuario&) */
inline std::pair<int, int> chaveDe(const RegistroExecucao& r) { return std::make_pair(r.idOcorrencia, 0); }
/** \copydoc chaveDe(const RegistroUsuario&) */
inline std::pair<int, int> chaveDe(const RegistroPendencia& r) { return std::make_pair(r.id, 0); }
/** \copydoc chaveDe(const RegistroUsuario&) */
inline std::pair<int, int> chaveDe(const RegistroAlerta& r) {
    return std::make_pair(r.idDestinatario, r.idPendencia);
}

/** \brief Data Mapper em memória (uma "tabela" num vetor). \tparam R registro. */
template <class R>
class MapeadorMemoria : public IMapeador<R> {
public:
    /** Tabela vazia. Entradas: nenhuma. Saída: nenhuma. */
    MapeadorMemoria() : IMapeador<R>(), linhas_(), escritas_(0) {}

    /** \copydoc IMapeador::inserir */
    virtual bool inserir(const R& r) {
        if (posicao(chaveDe(r)) >= 0) return false;
        linhas_.push_back(r);
        ++escritas_;
        return true;
    }

    /** \copydoc IMapeador::atualizar */
    virtual bool atualizar(const R& r) {
        const int i = posicao(chaveDe(r));
        if (i < 0) return false;
        linhas_[i] = r;
        ++escritas_;
        return true;
    }

    /** \copydoc IMapeador::listar */
    virtual std::vector<R> listar() const {
        std::vector<R> copia(linhas_);
        std::sort(copia.begin(), copia.end(), menor);
        return copia;
    }

    /** \copydoc IMapeador::removerTodos */
    virtual void removerTodos() { linhas_.clear(); }

    /** Entradas: nenhuma. Saída: quantas inserções e atualizações aconteceram. */
    int escritas() const { return escritas_; }

private:
    /** Entrada: chave. Saída: posição da linha ou -1. */
    int posicao(const std::pair<int, int>& chave) const {
        for (size_t i = 0; i < linhas_.size(); ++i)
            if (chaveDe(linhas_[i]) == chave) return static_cast<int>(i);
        return -1;
    }

    /** Ordem de chave. */
    static bool menor(const R& a, const R& b) { return chaveDe(a) < chaveDe(b); }

    std::vector<R> linhas_;  ///< linhas da "tabela"
    int escritas_;           ///< inserções e atualizações aceitas
};

/** \brief Acesso a dados em memória (as cinco "tabelas"), para injetar nos testes. */
class AcessoDadosMemoria : public IAcessoDados {
public:
    /** Entrada: se o "banco" está pronto (false simula um banco que não abriu). */
    explicit AcessoDadosMemoria(bool pronto = true)
        : IAcessoDados(), pronto_(pronto), usuarios_(), ocorrencias_(), execucoes_(),
          pendencias_(), alertas_() {}

    /** \copydoc IAcessoDados::pronto */
    virtual bool pronto() const { return pronto_; }
    /** \copydoc IAcessoDados::descricao */
    virtual std::string descricao() const { return "Memoria (teste)"; }
    /** \copydoc IAcessoDados::usuarios */
    virtual MapeadorMemoria<RegistroUsuario>& usuarios() { return usuarios_; }
    /** \copydoc IAcessoDados::ocorrencias */
    virtual MapeadorMemoria<RegistroOcorrencia>& ocorrencias() { return ocorrencias_; }
    /** \copydoc IAcessoDados::execucoes */
    virtual MapeadorMemoria<RegistroExecucao>& execucoes() { return execucoes_; }
    /** \copydoc IAcessoDados::pendencias */
    virtual MapeadorMemoria<RegistroPendencia>& pendencias() { return pendencias_; }
    /** \copydoc IAcessoDados::alertas */
    virtual MapeadorMemoria<RegistroAlerta>& alertas() { return alertas_; }
    /** \copydoc IAcessoDados::limparTudo */
    virtual void limparTudo() {
        usuarios_.removerTodos();
        ocorrencias_.removerTodos();
        execucoes_.removerTodos();
        pendencias_.removerTodos();
        alertas_.removerTodos();
    }

private:
    bool pronto_;                                  ///< simula o banco aberto
    MapeadorMemoria<RegistroUsuario> usuarios_;       ///< tabela usuarios
    MapeadorMemoria<RegistroOcorrencia> ocorrencias_; ///< tabela ocorrencias
    MapeadorMemoria<RegistroExecucao> execucoes_;     ///< tabela execucoes
    MapeadorMemoria<RegistroPendencia> pendencias_;   ///< tabela pendencias_sla
    MapeadorMemoria<RegistroAlerta> alertas_;         ///< tabela alertas
};

#endif
