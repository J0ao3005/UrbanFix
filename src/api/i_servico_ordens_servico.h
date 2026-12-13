#ifndef URBANFIX_I_SERVICO_ORDENS_SERVICO_H
#define URBANFIX_I_SERVICO_ORDENS_SERVICO_H

#include "alerta.h"
#include "colecao.h"
#include "consulta.h"
#include "execucao_os.h"
#include "filtro_alerta.h"
#include "filtro_historico.h"
#include "i_servico.h"
#include "ocorrencia.h"
#include "pendencia_sla.h"

// INTERFACE da API: execução de Ordens de Serviço, histórico, SLA e alertas
// ("Registrar execução de OS", "Consultar histórico de OS e cumprimento de SLA" e
// "Alerta sobre pendência de SLA"). Implementa o contrato Consulta duas vezes.
// Classe concreta: ServicoOrdensServico (servico_ordens_servico.h). Instância:
// IFabricaUrbanFix::criarServicoOrdensServico(). Classe abstrata; cópia proibida.
class IServicoOrdensServico : public virtual IServico,
                              public Consulta<ExecucaoOS, FiltroHistorico>,
                              public Consulta<Alerta, FiltroAlerta> {
public:
    /** Destrutor virtual. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~IServicoOrdensServico() {}

    // As duas consultas ficam visíveis pelo mesmo nome; o tipo do filtro escolhe qual roda.
    using Consulta<ExecucaoOS, FiltroHistorico>::query;
    using Consulta<Alerta, FiltroAlerta>::query;

    /**
     * Lista a fila pendente de uma equipe.
     * Entradas: idEquipe (equipe consultada) e idSessao (quem pede).
     * Saída: ocorrências "Confirmada" da equipe (Equipe de Campo só vê a própria;
     *        Gestor e Administrador, qualquer equipe; outros papéis: vazia).
     */
    virtual Colecao<Ocorrencia> listPending(int idEquipe, int idSessao) const = 0;

    /**
     * Registra a execução da OS de uma ocorrência.
     * Entradas: idOcorrencia, execucao (situação, foto e data/hora opcionais) e idSessao.
     * Saída: true se gravou; false se alguma validação falhou (nada muda).
     */
    virtual bool record(int idOcorrencia, const ExecucaoOS& execucao, int idSessao) = 0;

    /**
     * Registra um lote de execuções da equipe (tudo ou nada).
     * Entradas: idEquipe (equipe do operador), lista de execuções e idSessao.
     * Saída: true se todas eram válidas e foram gravadas; false caso contrário (nada é gravado).
     */
    virtual bool record(int idEquipe, const Colecao<ExecucaoOS>& lista, int idSessao) = 0;

    /**
     * Calcula o tempo de resolução.
     * Entradas: idOcorrencia, minutos (saída) e idSessao.
     * Saída: true se a ocorrência foi concluída e o pedido está no escopo
     *        (nesse caso 'minutos' recebe o tempo); false caso contrário ('minutos' não muda).
     */
    virtual bool resolutionTime(int idOcorrencia, int& minutos, int idSessao) const = 0;

    /**
     * Consulta o histórico de execuções (herdada de Consulta<ExecucaoOS, FiltroHistorico>).
     * Entradas: filtro (período, cidadão e equipe) e idSessao.
     * Saída: execuções encontradas (vazia se não houver ou fora do escopo).
     */
    virtual Colecao<ExecucaoOS> query(const FiltroHistorico& filtro, int idSessao) = 0;

    /**
     * Calcula o percentual de cumprimento de SLA.
     * Entradas: filtro, percentual (saída) e idSessao.
     * Saída: true se calculou; false se fora do escopo ou sem execuções ('percentual' não muda).
     */
    virtual bool slaPercentage(const FiltroHistorico& filtro, double& percentual, int idSessao) = 0;

    /**
     * Rotina interna de alertas (somente a sessão do Sistema).
     * Entrada: idSessao do Sistema.
     * Saída: true se a rotina rodou; false se a sessão não for do Sistema.
     */
    virtual bool generatePendingAlerts(int idSessao) = 0;

    /**
     * Consulta os alertas do usuário em sessão (herdada de Consulta<Alerta, FiltroAlerta>).
     * Entradas: filtro (sem critérios) e idSessao.
     * Saída: alertas do usuário ligados a pendências abertas.
     */
    virtual Colecao<Alerta> query(const FiltroAlerta& filtro, int idSessao) = 0;

    /**
     * Consulta uma pendência de SLA (usada para detalhar os alertas).
     * Entradas: idPendencia, pendencia (saída) e idSessao.
     * Escopo: Gestor Público e Administrador veem qualquer pendência; Equipe de Campo,
     *         só as da própria equipe; outros papéis, nenhuma.
     * Saída: true se a pendência existe e está no escopo (nesse caso 'pendencia' recebe uma
     *        cópia); false caso contrário ('pendencia' não muda).
     */
    virtual bool pendingSla(int idPendencia, PendenciaSLA& pendencia, int idSessao) const = 0;

    /**
     * Ajusta o prazo do SLA usado para decidir entre "Concluida" e "Concluida com Atraso"
     * (Sprint 10: a regra é escolhida pela aplicação, veja FrameworkUrbanFix).
     * Entrada: horas (> 0). Saída: true se aceitou; false se horas <= 0 (o prazo não muda).
     */
    virtual bool setSlaHours(int horas) = 0;

    /** Entradas: nenhuma. Saída: prazo do SLA em horas (48 se nunca foi ajustado). */
    virtual int slaHours() const = 0;

protected:
    /** Construtor protegido. Entradas: nenhuma. */
    IServicoOrdensServico() {}
};

#endif
