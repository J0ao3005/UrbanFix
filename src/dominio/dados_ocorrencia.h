#ifndef URBANFIX_DADOS_OCORRENCIA_H
#define URBANFIX_DADOS_OCORRENCIA_H

#include <ctime>
#include <string>

#include "data.h"
#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de DadosOcorrencia: guarda os dados informados pelo Cidadão e calcula o prazo.
// Lado "implementação" do idioma Handle-Body; o cliente usa a classe DadosOcorrencia (o handle),
// que delega a este corpo.
class DadosOcorrenciaBody : public Body {
public:
    /** Construtor (também é o padrão, usado pelo Handle). Saída: dados vazios (equipe 0). */
    DadosOcorrenciaBody(const std::string& titulo = "", const Data& data = Data(),
                        const std::string& horario = "", const std::string& local = "",
                        const std::string& foto = "", const std::string& categoria = "",
                        const std::string& porte = "", int idEquipe = 0);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~DadosOcorrenciaBody();

    std::string title() const;
    Data date() const;
    std::string startTime() const;
    std::string place() const;
    std::string photo() const;
    std::string category() const;
    std::string weight() const;
    int teamId() const;
    bool validStartTime() const;
    bool limitTime(int sla, std::time_t& limite) const;

private:
    DadosOcorrenciaBody(const DadosOcorrenciaBody&);             // cópia proibida (o handle compartilha o corpo)
    DadosOcorrenciaBody& operator=(const DadosOcorrenciaBody&);  // atribuição proibida

    std::string titulo_;
    std::string horario_;
    std::string local_;
    std::string foto_;
    std::string categoria_;
    std::string porte_;
    Data data_;
    int idEquipe_;
};

// Dados de entrada de uma ocorrência urbana informados pelo Cidadão (ValueObject).
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo DadosOcorrenciaBody.
class DadosOcorrencia : public Handle<DadosOcorrenciaBody> {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: dados vazios (equipe 0). */
    DadosOcorrencia();

    /**
     * Construtor com valores.
     * Entradas:
     *   titulo    - título curto do problema (ex.: "Buraco na via")
     *   data      - data do registro
     *   horario   - horário do registro no formato "HH:MM"
     *   local     - endereço com coordenadas GPS
     *   foto      - arquivo da fotografia do problema
     *   categoria - "Pavimentacao", "Iluminacao", "Limpeza" ou outra da prefeitura
     *   porte     - "Leve" ou "Pesado"
     *   idEquipe  - equipe responsável pela área
     * Saída: objeto com os dados informados (a validação é feita no ServicoOcorrencias).
     */
    DadosOcorrencia(const std::string& titulo, const Data& data, const std::string& horario,
                    const std::string& local, const std::string& foto,
                    const std::string& categoria, const std::string& porte, int idEquipe);

    /** Construtor de cópia. Entrada: outros dados. Saída: objeto que compartilha o corpo dos outros (valor imutável, equivale a uma cópia independente). */
    DadosOcorrencia(const DadosOcorrencia& outro);

    /** Atribuição. Entrada: outros dados. Saída: referência a este objeto, igual ao outro. */
    DadosOcorrencia& operator=(const DadosOcorrencia& outro);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~DadosOcorrencia();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: título. */
    std::string title() const;
    /** Entradas: nenhuma. Saída: data do registro. */
    Data date() const;
    /** Entradas: nenhuma. Saída: horário "HH:MM" do registro. */
    std::string startTime() const;
    /** Entradas: nenhuma. Saída: endereço/GPS. */
    std::string place() const;
    /** Entradas: nenhuma. Saída: arquivo da foto. */
    std::string photo() const;
    /** Entradas: nenhuma. Saída: categoria. */
    std::string category() const;
    /** Entradas: nenhuma. Saída: porte ("Leve" ou "Pesado"). */
    std::string weight() const;
    /** Entradas: nenhuma. Saída: id da equipe responsável. */
    int teamId() const;

    /** Entradas: nenhuma. Saída: true se o horário estiver no formato HH:MM, de 00:00 a 23:59. */
    bool validStartTime() const;

    /**
     * Calcula o limite (prazo) de atendimento.
     * Entradas:
     *   sla    - prazo em horas a partir da abertura (0 devolve o próprio instante de abertura)
     *   limite - (saída) instante limite, em segundos desde 01/01/1970
     * Saída: true se a data e o horário são válidos e sla >= 0; false caso contrário
     *        (nesse caso 'limite' não muda).
     */
    bool limitTime(int sla, std::time_t& limite) const;
};

#endif
