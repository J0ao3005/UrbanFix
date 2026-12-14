#ifndef URBANFIX_I_REPOSITORIO_H
#define URBANFIX_I_REPOSITORIO_H

#include <string>
#include <vector>

#include "alerta.h"
#include "data.h"
#include "i_acesso_dados.h"
#include "execucao_os.h"
#include "ocorrencia.h"
#include "pendencia_sla.h"
#include "usuario.h"

// INTERFACE do armazenamento. Os serviços e as regras dependem só deste contrato; a
// classe concreta é o singleton Repositorio (repositorio.h), obtido pela função global
// repositorio(). A partir da Sprint 10 ele também grava num banco injetado (setStorage).
// Os dados só são alterados pelas operações de gravação abaixo (não há acesso de
// escrita direto aos vetores).
// Classe abstrata: só existe por referência; cópia proibida.
class IRepositorio {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~IRepositorio() {}

    // ---------------- ciclo de vida ----------------

    /** Apaga todos os dados e reinicia os ids. Entradas: nenhuma. Saída: nenhuma. */
    virtual void clear() = 0;

    /** Entradas: nenhuma. Saída: um id novo e único (a partir de 100). */
    virtual int newId() = 0;

    // ---------------- armazenamento persistente (Sprint 10) ----------------

    /**
     * INJEÇÃO do componente de acesso a dados. A partir daqui o repositório carrega o
     * conteúdo do banco e grava nele cada alteração (a memória continua sendo a área de
     * trabalho das regras). Sem armazenamento, o repositório funciona só em memória.
     * Entrada: acesso a dados (não passa a pertencer ao repositório) ou 0 para desligar.
     * Saída: true se o armazenamento foi aceito e carregado (ou desligado); false se ele não
     *        está pronto (nesse caso nada muda).
     */
    virtual bool setStorage(IAcessoDados* dados) = 0;

    /** Entradas: nenhuma. Saída: o armazenamento injetado (0 se só em memória). */
    virtual IAcessoDados* storage() const = 0;

    // ---------------- leitura ----------------

    /** Entradas: nenhuma. Saída: usuários cadastrados (somente leitura). */
    virtual const std::vector<Usuario>& users() const = 0;
    /** Entradas: nenhuma. Saída: ocorrências registradas (somente leitura). */
    virtual const std::vector<Ocorrencia>& occurrences() const = 0;
    /** Entradas: nenhuma. Saída: execuções de OS gravadas (somente leitura). */
    virtual const std::vector<ExecucaoOS>& executions() const = 0;
    /** Entradas: nenhuma. Saída: pendências de SLA (somente leitura). */
    virtual const std::vector<PendenciaSLA>& pendingSlas() const = 0;
    /** Entradas: nenhuma. Saída: alertas gerados (somente leitura). */
    virtual const std::vector<Alerta>& alerts() const = 0;

    // ---------------- gravação ----------------

    /** Entrada: usuário (copiado). Saída: nenhuma. */
    virtual void addUser(const Usuario& usuario) = 0;

    /** Entrada: ocorrência (copiada). Saída: nenhuma. */
    virtual void addOccurrence(const Ocorrencia& ocorrencia) = 0;

    /**
     * Troca a situação de uma ocorrência.
     * Entradas: protocolo e nova situação.
     * Saída: true se a ocorrência existe e foi atualizada; false caso contrário.
     */
    virtual bool updateOccurrenceStatus(int idOcorrencia, const std::string& situacao) = 0;

    /** Entrada: execução de OS (copiada). Saída: nenhuma. */
    virtual void addExecution(const ExecucaoOS& execucao) = 0;

    /**
     * Acrescenta uma pendência de SLA (também usada por sistemas externos).
     * Entrada: pendência (copiada). Saída: nenhuma.
     */
    virtual void addPendingSla(const PendenciaSLA& pendencia) = 0;

    /**
     * Troca o estado de uma pendência.
     * Entradas: id da pendência e novo estado ("Aberta" ou "Tratada").
     * Saída: true se a pendência existe e foi atualizada; false caso contrário.
     */
    virtual bool updatePendingSlaStatus(int idPendencia, const std::string& estado) = 0;

    /**
     * Acrescenta um alerta sem duplicar.
     * Entrada: alerta (copiado).
     * Saída: true se foi gravado; false se já existia alerta para o mesmo destinatário e pendência.
     */
    virtual bool addAlert(const Alerta& alerta) = 0;

    // ---------------- consultas usadas pelas regras ----------------

    /** Entrada: id da equipe. Saída: quantidade de ocorrências "Confirmada" da equipe. */
    virtual int countActiveByTeam(int idEquipe) const = 0;

    /** Entradas: id da equipe e data. Saída: quantidade de ocorrências "Pesado" da equipe na data. */
    virtual int countHeavyByTeamAndDate(int idEquipe, const Data& data) const = 0;

    // ---------------- buscas ----------------

    /** Entrada: id do usuário. Saída: ponteiro constante para o usuário, ou 0. */
    virtual const Usuario* findUser(int id) const = 0;
    /** Entrada: protocolo. Saída: ponteiro constante para a ocorrência, ou 0. */
    virtual const Ocorrencia* findOccurrence(int id) const = 0;
    /** Entrada: id da pendência. Saída: ponteiro constante para a pendência, ou 0. */
    virtual const PendenciaSLA* findPendingSla(int id) const = 0;
    /** Entrada: protocolo. Saída: ponteiro constante para a execução registrada, ou 0. */
    virtual const ExecucaoOS* findExecution(int idOcorrencia) const = 0;
    /** Entrada: id da equipe. Saída: true se existe Equipe de Campo cadastrada com esse id. */
    virtual bool teamExists(int idEquipe) const = 0;
    /** Entradas: endereço e categoria. Saída: true se já existe ocorrência "Confirmada" igual. */
    virtual bool hasActiveService(const std::string& local, const std::string& categoria) const = 0;
    /** Entrada: protocolo. Saída: true se há pendência "Aberta" para a ocorrência. */
    virtual bool hasOpenPending(int idOcorrencia) const = 0;

protected:
    /** Construtor protegido. Entradas: nenhuma. */
    IRepositorio() {}

private:
    IRepositorio(const IRepositorio&);             // cópia proibida
    IRepositorio& operator=(const IRepositorio&);  // atribuição proibida
};

/**
 * Função global de acesso ao armazenamento.
 * Entradas: nenhuma.
 * Saída: referência à interface do único Repositorio (singleton) do programa.
 */
IRepositorio& repositorio();

#endif
