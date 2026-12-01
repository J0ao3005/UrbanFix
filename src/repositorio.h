#ifndef URBANFIX_REPOSITORIO_H
#define URBANFIX_REPOSITORIO_H

#include <string>
#include <vector>

#include "alerta.h"
#include "data.h"
#include "execucao_os.h"
#include "ocorrencia.h"
#include "pendencia_sla.h"
#include "usuario.h"

// Singleton: único dono dos dados em memória. Compõe as entidades por valor
// (vector<T>): clear() ou a destruição do Repositorio exclui tudo em cascata.
// Cópia proibida.
class Repositorio {
public:
    // ---------------- dados (composição por valor) ----------------
    std::vector<Usuario> usuarios;
    std::vector<Ocorrencia> ocorrencias;
    std::vector<ExecucaoOS> execucoesOS;
    std::vector<PendenciaSLA> pendenciasSLA;  // também recebe pendências de sistemas externos
    std::vector<Alerta> alertas;

    /** Entradas: nenhuma. Saída: referência à instância única do Repositorio. */
    static Repositorio& instance();

    /** Apaga todos os dados e reinicia os ids. Entradas: nenhuma. Saída: nenhuma. */
    void clear();

    /** Entradas: nenhuma. Saída: um id novo e único (a partir de 100). */
    int newId();

    // ---------------- consultas usadas pelas regras ----------------

    /**
     * Entrada: id da equipe.
     * Saída: quantidade de ocorrências "Confirmada" (ativas) da equipe.
     */
    int countActiveByTeam(int idEq) const;

    /**
     * Entradas: id da equipe e data.
     * Saída: quantidade de ocorrências de porte "Pesado" da equipe naquela data.
     */
    int countHeavyByTeamAndDate(int idEq, const Data& d) const;

    // ---------------- buscas ----------------

    /** Entrada: id do usuário. Saída: ponteiro constante para o usuário, ou 0 se não existir. */
    const Usuario* findUser(int id) const;

    /** Entrada: protocolo da ocorrência. Saída: ponteiro constante para a ocorrência, ou 0. */
    const Ocorrencia* findOccurrence(int id) const;

    /** Entrada: id da pendência. Saída: ponteiro constante para a pendência, ou 0. */
    const PendenciaSLA* findPendingSla(int id) const;

    // ---------------- auxiliares (usados pelos serviços) ----------------

    /** Entrada: protocolo da ocorrência. Saída: ponteiro para a execução registrada, ou 0. */
    const ExecucaoOS* findExecution(int idOcorrencia) const;

    /** Entrada: id da equipe. Saída: true se existe Equipe de Campo cadastrada com esse id. */
    bool teamExists(int idEq) const;

    /**
     * Entradas: endereço e categoria.
     * Saída: true se já existe ocorrência "Confirmada" com o mesmo endereço e categoria.
     */
    bool hasActiveService(const std::string& local, const std::string& categoria) const;

    /** Entrada: protocolo da ocorrência. Saída: true se há pendência "Aberta" para ela. */
    bool hasOpenPending(int idOcorrencia) const;

private:
    /** Construtor privado (singleton). Entradas: nenhuma. Saída: repositório vazio. */
    Repositorio();
    Repositorio(const Repositorio&);             // cópia proibida
    Repositorio& operator=(const Repositorio&);  // atribuição proibida
    /** Destrutor privado: só a instância estática é destruída, ao fim do programa. */
    ~Repositorio();

    int proximoId_;
};

#endif
