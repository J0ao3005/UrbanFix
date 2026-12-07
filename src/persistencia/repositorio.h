#ifndef URBANFIX_REPOSITORIO_H
#define URBANFIX_REPOSITORIO_H

#include <string>
#include <vector>

#include "i_repositorio.h"

// CLASSE CONCRETA da interface IRepositorio. Singleton: único dono dos dados em
// memória. Compõe as entidades por valor (vector<T>): clear() ou a destruição do
// Repositorio exclui tudo em cascata. Os vetores são privados: leitura pelas
// consultas e escrita só pelas operações de gravação da interface. Cópia proibida.
class Repositorio : public IRepositorio {
public:
    /** Entradas: nenhuma. Saída: referência à instância única do Repositorio. */
    static Repositorio& instance();

    // ---------------- ciclo de vida ----------------

    /** Apaga todos os dados e reinicia os ids. Entradas: nenhuma. Saída: nenhuma. */
    virtual void clear();

    /** Entradas: nenhuma. Saída: um id novo e único (a partir de 100). */
    virtual int newId();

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

    int proximoId_;
    std::vector<Usuario> usuarios_;
    std::vector<Ocorrencia> ocorrencias_;
    std::vector<ExecucaoOS> execucoesOS_;
    std::vector<PendenciaSLA> pendenciasSLA_;  // também recebe pendências de sistemas externos
    std::vector<Alerta> alertas_;
};

#endif
