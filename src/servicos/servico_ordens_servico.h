#ifndef URBANFIX_SERVICO_ORDENS_SERVICO_H
#define URBANFIX_SERVICO_ORDENS_SERVICO_H

#include <ctime>

#include "alerta.h"
#include "execucao_os.h"
#include "filtro_alerta.h"
#include "filtro_historico.h"
#include "i_servico_ordens_servico.h"
#include "ocorrencia.h"
#include "servico.h"

// CORPO (Body) de ServicoOrdensServico: implementa a execução de Ordens de Serviço, o
// histórico, o SLA e os alertas. Herda de ServicoBody a guarda das sessões. Lado
// "implementação" do idioma Handle-Body; o ServicoOrdensServico (handle) delega a este corpo.
// Os métodos privados (prepare, commit e history) ficam aqui, escondidos do cliente.
class ServicoOrdensServicoBody : public ServicoBody {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: corpo sem sessões. */
    ServicoOrdensServicoBody();
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~ServicoOrdensServicoBody();

    Colecao<Ocorrencia> listPending(int idEquipe, int idSessao) const;
    bool record(int idOc, const ExecucaoOS& exec, int idSessao);
    bool record(int idEq, const Colecao<ExecucaoOS>& lista, int idSessao);
    bool resolutionTime(int idOc, int& minutos, int idSessao) const;
    Colecao<ExecucaoOS> query(const FiltroHistorico& f, int idSessao);
    bool slaPercentage(const FiltroHistorico& f, double& perc, int idSessao);
    bool generatePendingAlerts(int idSessao);
    Colecao<Alerta> query(const FiltroAlerta& f, int idSessao);
    bool pendingSla(int idPendencia, PendenciaSLA& pendencia, int idSessao) const;
    bool setSlaHours(int horas);
    int slaHours() const;

private:
    ServicoOrdensServicoBody(const ServicoOrdensServicoBody&);             // cópia proibida
    ServicoOrdensServicoBody& operator=(const ServicoOrdensServicoBody&);  // atribuição proibida

    /**
     * Valida uma execução e monta a versão a gravar.
     * Entradas: equipe (usuário em sessão), idOc, exec e pronta (saída).
     * Saída: true se válida (pronta recebe situação final, equipe e instante).
     */
    bool prepare(const Usuario& equipe, int idOc, const ExecucaoOS& exec, ExecucaoOS& pronta) const;

    /** Grava a execução pronta e atualiza a situação da ocorrência. Entrada: execução. Saída: nenhuma. */
    void commit(const ExecucaoOS& pronta);

    /**
     * Histórico com o escopo do papel.
     * Entradas: f, idSessao e permitido (saída: false se o pedido estiver fora do escopo).
     * Saída: execuções encontradas.
     */
    Colecao<ExecucaoOS> history(const FiltroHistorico& f, int idSessao, bool& permitido) const;

    int horasSla_;  ///< prazo do SLA em horas (padrão Sla::HORAS)
};

// CLASSE CONCRETA da interface IServicoOrdensServico: execução de Ordens de
// Serviço, histórico, SLA e alertas (implementa o contrato Consulta duas vezes:
// histórico e alertas). Herda de Servico a guarda das sessões. É o HANDLE do idioma
// Handle-Body (template Handle<T>): no construtor troca o corpo de Servico por um
// ServicoOrdensServicoBody e delega a ele. Cópia proibida.
class ServicoOrdensServico : public IServicoOrdensServico, public Servico {
public:
    /** Construtor padrão. Entradas: nenhuma. Saída: serviço sem sessões. */
    ServicoOrdensServico();

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo). */
    virtual ~ServicoOrdensServico();

    /**
     * Lista a fila pendente de uma equipe.
     * Entradas: idEquipe (equipe consultada) e idSessao (quem pede).
     * Saída: Colecao<Ocorrencia> com as ocorrências "Confirmada" da equipe. Equipe de Campo
     *        só vê a própria; Gestor e Administrador, qualquer equipe; outros papéis: vazia.
     */
    virtual Colecao<Ocorrencia> listPending(int idEquipe, int idSessao) const;

    /**
     * Registra a execução da OS de uma ocorrência.
     * Entradas:
     *   idOc     - protocolo da ocorrência
     *   exec     - situação, foto e (opcional) data/hora do reparo
     *   idSessao - sessão de quem pede (Equipe de Campo da mesma equipe da ocorrência)
     * Validações: sessão de Equipe de Campo da equipe da ocorrência (exclusividade);
     *   ocorrência existente, "Confirmada" e sem execução; situação válida; foto não
     *   vazia; reparo com data/hora válidas e não anterior à abertura.
     * O serviço decide "Concluida" (dentro do SLA de 48 h) ou "Concluida com Atraso" e
     * atualiza a ocorrência para "Realizada" ou "Impedida", liberando a vaga da equipe.
     * Saída: true se gravou; false se alguma validação falhou (nada muda).
     */
    virtual bool record(int idOc, const ExecucaoOS& exec, int idSessao);

    /**
     * Registra um lote de execuções da equipe (tudo ou nada).
     * Entradas: idEq (equipe do operador), lista de execuções e idSessao.
     * Saída: true se todas eram válidas e foram gravadas; false se alguma falhou
     *        (nesse caso nenhuma é gravada).
     */
    virtual bool record(int idEq, const Colecao<ExecucaoOS>& lista, int idSessao);

    /**
     * Calcula o tempo de resolução.
     * Entradas:
     *   idOc     - protocolo da ocorrência
     *   minutos  - (saída) minutos entre a abertura e o registro do reparo
     *   idSessao - Equipe de Campo da equipe da ocorrência, Gestor ou Administrador
     * Saída: true se a ocorrência foi concluída e o pedido está no escopo; false caso
     *        contrário (nesse caso 'minutos' não muda).
     */
    virtual bool resolutionTime(int idOc, int& minutos, int idSessao) const;

    /**
     * Consulta o histórico de execuções.
     * Entradas: f (período, cidadão e equipe) e idSessao.
     * Escopo: Cidadão só o próprio; Equipe de Campo só a própria equipe; Gestor e
     *         Administrador, qualquer um. O período filtra pela data da ocorrência.
     * Saída: Colecao<ExecucaoOS> encontrada (vazia se não houver ou fora do escopo).
     */
    virtual Colecao<ExecucaoOS> query(const FiltroHistorico& f, int idSessao);

    /**
     * Calcula o percentual de cumprimento de SLA.
     * Entradas:
     *   f        - mesmo filtro do histórico
     *   perc     - (saída) execuções "Concluida" (no prazo) / execuções no período * 100
     *   idSessao - sessão de quem pede (mesmo escopo do histórico)
     * Saída: true se calculou; false se o pedido está fora do escopo ou não há execuções
     *        (nesse caso 'perc' não muda).
     */
    virtual bool slaPercentage(const FiltroHistorico& f, double& perc, int idSessao);

    /**
     * Rotina interna de alertas (somente a sessão do Sistema).
     * Entrada: idSessao do Sistema.
     * Efeitos: 1) cria pendência para ocorrência "Confirmada" com prazo vencido;
     *          2) marca "Tratada" a pendência cuja ocorrência deixou de estar Confirmada;
     *          3) cria um alerta por Gestor da equipe de cada pendência aberta, sem duplicar.
     * Saída: true se a rotina rodou; false se a sessão não for do Sistema.
     */
    virtual bool generatePendingAlerts(int idSessao);

    /**
     * Consulta os alertas do usuário em sessão.
     * Entradas: f (sem critérios) e idSessao.
     * Saída: Colecao<Alerta> com os alertas do usuário ligados a pendências abertas.
     */
    virtual Colecao<Alerta> query(const FiltroAlerta& f, int idSessao);

    /**
     * Consulta uma pendência de SLA.
     * Entradas: idPendencia, pendencia (saída) e idSessao.
     * Escopo: Gestor Público e Administrador, qualquer pendência; Equipe de Campo, só as da própria equipe.
     * Saída: true se a pendência existe e está no escopo ('pendencia' recebe a cópia); false caso contrário.
     */
    virtual bool pendingSla(int idPendencia, PendenciaSLA& pendencia, int idSessao) const;

    /** \copydoc IServicoOrdensServico::setSlaHours */
    virtual bool setSlaHours(int horas);

    /** \copydoc IServicoOrdensServico::slaHours */
    virtual int slaHours() const;

private:
    ServicoOrdensServico(const ServicoOrdensServico&);             // cópia proibida
    ServicoOrdensServico& operator=(const ServicoOrdensServico&);  // atribuição proibida

    /** Entradas: nenhuma. Saída: o corpo, visto como ServicoOrdensServicoBody. */
    ServicoOrdensServicoBody* corpo() const;
};

#endif
