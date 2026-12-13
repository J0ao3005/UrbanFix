#ifndef URBANFIX_REPOSITORIO_H
#define URBANFIX_REPOSITORIO_H

#include <string>
#include <vector>

#include "handle_body.h"
#include "handle_body_apoio.h"
#include "i_repositorio.h"

// CORPO (Body) de Repositorio: único dono dos dados em memória. Compõe as entidades por
// valor (vector<T>): clear() ou a destruição do corpo exclui tudo em cascata. Lado
// "implementação" do idioma Handle-Body; o singleton Repositorio (o handle) delega a este corpo.
// Os vetores são privados: leitura pelas consultas e escrita só pelas operações de gravação.
class RepositorioBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle). Entradas: nenhuma. Saída: repositório vazio (ids a partir de 100). */
    RepositorioBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (os vetores destroem as entidades). */
    virtual ~RepositorioBody();

    void clear();
    int newId();
    bool setStorage(IAcessoDados* dados);
    IAcessoDados* storage() const;

    const std::vector<Usuario>& users() const;
    const std::vector<Ocorrencia>& occurrences() const;
    const std::vector<ExecucaoOS>& executions() const;
    const std::vector<PendenciaSLA>& pendingSlas() const;
    const std::vector<Alerta>& alerts() const;

    void addUser(const Usuario& usuario);
    void addOccurrence(const Ocorrencia& ocorrencia);
    bool updateOccurrenceStatus(int idOcorrencia, const std::string& situacao);
    void addExecution(const ExecucaoOS& execucao);
    void addPendingSla(const PendenciaSLA& pendencia);
    bool updatePendingSlaStatus(int idPendencia, const std::string& estado);
    bool addAlert(const Alerta& alerta);

    int countActiveByTeam(int idEquipe) const;
    int countHeavyByTeamAndDate(int idEquipe, const Data& data) const;

    const Usuario* findUser(int id) const;
    const Ocorrencia* findOccurrence(int id) const;
    const PendenciaSLA* findPendingSla(int id) const;
    const ExecucaoOS* findExecution(int idOcorrencia) const;
    bool teamExists(int idEquipe) const;
    bool hasActiveService(const std::string& local, const std::string& categoria) const;
    bool hasOpenPending(int idOcorrencia) const;

private:
    RepositorioBody(const RepositorioBody&);             // cópia proibida
    RepositorioBody& operator=(const RepositorioBody&);  // atribuição proibida

    int proximoId_;
    IAcessoDados* dados_;  // armazenamento injetado (0 = só memória); não pertence ao corpo
    std::vector<Usuario> usuarios_;
    std::vector<Ocorrencia> ocorrencias_;
    std::vector<ExecucaoOS> execucoesOS_;
    std::vector<PendenciaSLA> pendenciasSLA_;  // também recebe pendências de sistemas externos
    std::vector<Alerta> alertas_;
};

// CLASSE CONCRETA da interface IRepositorio. Singleton: único objeto do programa. É o
// HANDLE do idioma Handle-Body (template Handle<T>): guarda só o RepositorioBody, que é
// dono dos dados, e delega a ele todas as operações. Cópia proibida.
class Repositorio : public IRepositorio, public Handle<RepositorioBody> {
public:
    /** Entradas: nenhuma. Saída: referência à instância única do Repositorio. */
    static Repositorio& instance();

    // ---------------- ciclo de vida ----------------

    /** Apaga todos os dados e reinicia os ids. Entradas: nenhuma. Saída: nenhuma. */
    virtual void clear();

    /** Entradas: nenhuma. Saída: um id novo e único (a partir de 100). */
    virtual int newId();
    virtual bool setStorage(IAcessoDados* dados);
    virtual IAcessoDados* storage() const;

    // ---------------- leitura ----------------

    /** Entradas: nenhuma. Saída: usuários cadastrados (somente leitura). */
    virtual const std::vector<Usuario>& users() const;
    /** Entradas: nenhuma. Saída: ocorrências registradas (somente leitura). */
    virtual const std::vector<Ocorrencia>& occurrences() const;
    /** Entradas: nenhuma. Saída: execuções de OS gravadas (somente leitura). */
    virtual const std::vector<ExecucaoOS>& executions() const;
    /** Entradas: nenhuma. Saída: pendências de SLA (somente leitura). */
    virtual const std::vector<PendenciaSLA>& pendingSlas() const;
    /** Entradas: nenhuma. Saída: alertas gerados (somente leitura). */
    virtual const std::vector<Alerta>& alerts() const;

    // ---------------- gravação ----------------

    /** Entrada: usuário (copiado). Saída: nenhuma. */
    virtual void addUser(const Usuario& usuario);
    /** Entrada: ocorrência (copiada). Saída: nenhuma. */
    virtual void addOccurrence(const Ocorrencia& ocorrencia);
    /** Entradas: protocolo e nova situação. Saída: true se a ocorrência existe e foi atualizada. */
    virtual bool updateOccurrenceStatus(int idOcorrencia, const std::string& situacao);
    /** Entrada: execução (copiada). Saída: nenhuma. */
    virtual void addExecution(const ExecucaoOS& execucao);
    /** Entrada: pendência (copiada). Saída: nenhuma. */
    virtual void addPendingSla(const PendenciaSLA& pendencia);
    /** Entradas: id da pendência e novo estado. Saída: true se a pendência existe e foi atualizada. */
    virtual bool updatePendingSlaStatus(int idPendencia, const std::string& estado);
    /** Entrada: alerta (copiado). Saída: true se gravou; false se já existia (mesmo destinatário e pendência). */
    virtual bool addAlert(const Alerta& alerta);

    // ---------------- consultas usadas pelas regras ----------------

    /** Entrada: id da equipe. Saída: quantidade de ocorrências "Confirmada" (ativas) da equipe. */
    virtual int countActiveByTeam(int idEquipe) const;
    /** Entradas: id da equipe e data. Saída: quantidade de ocorrências "Pesado" da equipe na data. */
    virtual int countHeavyByTeamAndDate(int idEquipe, const Data& data) const;

    // ---------------- buscas ----------------

    /** Entrada: id do usuário. Saída: ponteiro constante para o usuário, ou 0 se não existir. */
    virtual const Usuario* findUser(int id) const;
    /** Entrada: protocolo da ocorrência. Saída: ponteiro constante para a ocorrência, ou 0. */
    virtual const Ocorrencia* findOccurrence(int id) const;
    /** Entrada: id da pendência. Saída: ponteiro constante para a pendência, ou 0. */
    virtual const PendenciaSLA* findPendingSla(int id) const;
    /** Entrada: protocolo da ocorrência. Saída: ponteiro para a execução registrada, ou 0. */
    virtual const ExecucaoOS* findExecution(int idOcorrencia) const;
    /** Entrada: id da equipe. Saída: true se existe Equipe de Campo cadastrada com esse id. */
    virtual bool teamExists(int idEquipe) const;
    /** Entradas: endereço e categoria. Saída: true se já existe ocorrência "Confirmada" igual. */
    virtual bool hasActiveService(const std::string& local, const std::string& categoria) const;
    /** Entrada: protocolo da ocorrência. Saída: true se há pendência "Aberta" para ela. */
    virtual bool hasOpenPending(int idOcorrencia) const;

private:
    /** Construtor privado (singleton). Entradas: nenhuma. Saída: repositório vazio. */
    Repositorio();
    Repositorio(const Repositorio&);             // cópia proibida
    Repositorio& operator=(const Repositorio&);  // atribuição proibida
    /** Destrutor privado: só a instância estática é destruída, ao fim do programa. */
    virtual ~Repositorio();
};

#endif
