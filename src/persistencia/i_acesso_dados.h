#ifndef URBANFIX_I_ACESSO_DADOS_H
#define URBANFIX_I_ACESSO_DADOS_H

/**
 * \file i_acesso_dados.h
 * \brief Contrato entre a camada de negócio e o componente de acesso a dados (Sprint 10).
 *
 * A lógica de negócio (UrbanFixCore) depende só deste cabeçalho; o componente de dados
 * (UrbanFixDados, SQLite) o implementa. Nenhum dos dois conhece a classe concreta do
 * outro: o objeto de dados é criado pelo executável e INJETADO no núcleo de negócio.
 *
 * Os registros abaixo são objetos de transferência simples (só dados, sem regras): o
 * negócio converte as suas entidades (Usuario, Ocorrencia...) em registros e de volta,
 * e o componente de dados guarda cada registro numa tabela por meio de um Data Mapper.
 *
 * Só usa a biblioteca padrão (compila em C++98 e sem Qt).
 */

#include <string>
#include <vector>

/** \brief Linha da tabela "usuarios". */
struct RegistroUsuario {
    int id;                  ///< chave primária
    std::string nome;        ///< nome completo
    std::string nascimento;  ///< data de nascimento no formato aaaa-mm-dd
    std::string vinculo;     ///< vínculo (Prefeitura, Comunidade...)
    std::string papel;       ///< papel (Cidadao, Equipe de Campo, Gestor Publico...)
    int idEquipe;            ///< equipe vinculada (0 = nenhuma)

    /** Registro vazio. Entradas: nenhuma. Saída: nenhuma. */
    RegistroUsuario() : id(0), nome(), nascimento(), vinculo(), papel(), idEquipe(0) {}
};

/** \brief Linha da tabela "ocorrencias". */
struct RegistroOcorrencia {
    int id;                 ///< chave primária (protocolo)
    int idCidadao;          ///< usuário que registrou
    std::string titulo;     ///< título informado
    std::string data;       ///< data da ocorrência (aaaa-mm-dd)
    std::string horario;    ///< horário da ocorrência (HH:MM)
    std::string local;      ///< endereço
    std::string foto;       ///< arquivo da foto
    std::string categoria;  ///< categoria do serviço
    std::string porte;      ///< Leve ou Pesado
    int idEquipe;           ///< equipe responsável
    std::string situacao;   ///< situação atual

    /** Registro vazio. Entradas: nenhuma. Saída: nenhuma. */
    RegistroOcorrencia()
        : id(0), idCidadao(0), titulo(), data(), horario(), local(), foto(), categoria(),
          porte(), idEquipe(0), situacao() {}
};

/** \brief Linha da tabela "execucoes" (uma por ocorrência). */
struct RegistroExecucao {
    int idOcorrencia;       ///< chave primária: a ocorrência executada
    std::string situacao;   ///< Concluida, Concluida com Atraso ou Impedida
    std::string foto;       ///< foto de comprovação
    std::string data;       ///< data do reparo (aaaa-mm-dd ou vazio)
    std::string horario;    ///< horário do reparo (HH:MM ou vazio)
    int idEquipe;           ///< equipe que executou
    long registradaEm;      ///< instante do registro (segundos desde 1970)

    /** Registro vazio. Entradas: nenhuma. Saída: nenhuma. */
    RegistroExecucao()
        : idOcorrencia(0), situacao(), foto(), data(), horario(), idEquipe(0), registradaEm(0) {}
};

/** \brief Linha da tabela "pendencias_sla". */
struct RegistroPendencia {
    int id;               ///< chave primária
    int idOcorrencia;     ///< ocorrência pendente
    int idEquipe;         ///< equipe responsável
    std::string estado;   ///< Aberta, Tratada...

    /** Registro vazio. Entradas: nenhuma. Saída: nenhuma. */
    RegistroPendencia() : id(0), idOcorrencia(0), idEquipe(0), estado() {}
};

/** \brief Linha da tabela "alertas" (chave: destinatário + pendência). */
struct RegistroAlerta {
    int idDestinatario;  ///< usuário que recebe o alerta
    int idPendencia;     ///< pendência de SLA que gerou o alerta

    /** Registro vazio. Entradas: nenhuma. Saída: nenhuma. */
    RegistroAlerta() : idDestinatario(0), idPendencia(0) {}
};

/**
 * \brief DATA MAPPER de uma tabela: move registros entre a memória e o banco.
 *
 * Cada tabela tem o seu mapeador; quem usa não escreve SQL nem conhece o banco.
 * \tparam R tipo do registro (RegistroUsuario, RegistroOcorrencia...)
 */
template <class R>
class IMapeador {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~IMapeador() {}

    /**
     * Grava um registro novo.
     * Entrada: registro. Saída: true se gravou; false se a chave já existe ou houve erro.
     */
    virtual bool inserir(const R& registro) = 0;

    /**
     * Regrava um registro existente (procurado pela chave).
     * Entrada: registro. Saída: true se a chave existia e foi regravada.
     */
    virtual bool atualizar(const R& registro) = 0;

    /** Entradas: nenhuma. Saída: todos os registros da tabela, em ordem de chave. */
    virtual std::vector<R> listar() const = 0;

    /** Apaga todos os registros da tabela. Entradas: nenhuma. Saída: nenhuma. */
    virtual void removerTodos() = 0;

protected:
    /** Só as classes derivadas constroem. Entradas: nenhuma. Saída: nenhuma. */
    IMapeador() {}

private:
    IMapeador(const IMapeador&);             // cópia proibida
    IMapeador& operator=(const IMapeador&);  // atribuição proibida
};

/**
 * \brief Componente de ACESSO A DADOS visto pela lógica de negócio.
 *
 * Reúne um Data Mapper por tabela. A implementação com SQLite está no componente
 * UrbanFixDados; os testes de negócio usam uma implementação em memória.
 */
class IAcessoDados {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~IAcessoDados() {}

    /** Entradas: nenhuma. Saída: true se o banco está aberto e pronto para uso. */
    virtual bool pronto() const = 0;

    /** Entradas: nenhuma. Saída: descrição do armazenamento (ex.: "SQLite: urbanfix.db"). */
    virtual std::string descricao() const = 0;

    /** Entradas: nenhuma. Saída: mapeador da tabela de usuários. */
    virtual IMapeador<RegistroUsuario>& usuarios() = 0;
    /** Entradas: nenhuma. Saída: mapeador da tabela de ocorrências. */
    virtual IMapeador<RegistroOcorrencia>& ocorrencias() = 0;
    /** Entradas: nenhuma. Saída: mapeador da tabela de execuções de OS. */
    virtual IMapeador<RegistroExecucao>& execucoes() = 0;
    /** Entradas: nenhuma. Saída: mapeador da tabela de pendências de SLA. */
    virtual IMapeador<RegistroPendencia>& pendencias() = 0;
    /** Entradas: nenhuma. Saída: mapeador da tabela de alertas. */
    virtual IMapeador<RegistroAlerta>& alertas() = 0;

    /** Apaga os dados de todas as tabelas (o esquema continua). Entradas: nenhuma. Saída: nenhuma. */
    virtual void limparTudo() = 0;

protected:
    /** Só as classes derivadas constroem. Entradas: nenhuma. Saída: nenhuma. */
    IAcessoDados() {}

private:
    IAcessoDados(const IAcessoDados&);             // cópia proibida
    IAcessoDados& operator=(const IAcessoDados&);  // atribuição proibida
};

#endif
