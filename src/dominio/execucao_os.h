#ifndef URBANFIX_EXECUCAO_OS_H
#define URBANFIX_EXECUCAO_OS_H

#include <ctime>
#include <string>

#include "data.h"

// Execução de uma Ordem de Serviço (cópia profunda). A Equipe de Campo informa
// ocorrência, situação, foto e, opcionalmente, a data/hora do reparo; o serviço
// confirma a situação final e chama attach() com a equipe e o instante do registro.
class ExecucaoOS {
public:
    // ---------------- forma canônica ----------------

    /**
     * Construtor (também é o construtor padrão, pois todos os parâmetros têm valor padrão).
     * Entradas:
     *   idOcorrencia    - protocolo da ocorrência atendida
     *   situacao        - "Concluida", "Concluida com Atraso" ou "Impedida"
     *   fotoComprovacao - arquivo da foto do reparo (obrigatória)
     *   data, horario   - quando o reparo aconteceu; Data() e "" significam "agora"
     * Saída: execução ainda não gravada (equipe 0 e recordedAt 0).
     */
    explicit ExecucaoOS(int idOcorrencia = 0, const std::string& situacao = "",
                        const std::string& fotoComprovacao = "", const Data& data = Data(),
                        const std::string& horario = "");

    /** Construtor de cópia. Entrada: outra execução. Saída: cópia independente. */
    ExecucaoOS(const ExecucaoOS& outra);

    /** Atribuição. Entrada: outra execução. Saída: referência a esta execução, igual à outra. */
    ExecucaoOS& operator=(const ExecucaoOS& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~ExecucaoOS();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: protocolo da ocorrência. */
    int occurrenceId() const;
    /** Entradas: nenhuma. Saída: situação da execução. */
    std::string status() const;
    /** Entradas: nenhuma. Saída: arquivo da foto de comprovação. */
    std::string proofPhoto() const;
    /** Entradas: nenhuma. Saída: data informada do reparo (Data() se não informada). */
    Data date() const;
    /** Entradas: nenhuma. Saída: horário informado do reparo ("" se não informado). */
    std::string time() const;
    /** Entradas: nenhuma. Saída: equipe que registrou (0 antes de attach()). */
    int teamId() const;
    /** Entradas: nenhuma. Saída: instante do registro em segundos (0 antes de attach()). */
    std::time_t recordedAt() const;

    // ---------------- alteração ----------------

    /**
     * Vincula a execução à equipe e ao instante do registro (chamado pelo serviço ao gravar).
     * Entradas: idEquipe (equipe da ocorrência) e quando (instante do reparo, em segundos).
     * Saída: nenhuma.
     */
    void attach(int idEquipe, std::time_t quando);

private:
    int idOcorrencia_;
    std::string situacao_;
    std::string foto_;
    Data data_;
    std::string horario_;
    int idEquipe_;
    std::time_t recordedAt_;
};

#endif
