#ifndef URBANFIX_DATA_H
#define URBANFIX_DATA_H

#include <ctime>
#include <string>

#include "handle_body.h"
#include "handle_body_apoio.h"

// CORPO (Body) de Data: guarda ano, mês e dia e implementa as operações de instância.
// Lado "implementação" do idioma Handle-Body: o cliente usa a classe Data (o handle),
// que só delega a este corpo. Os corpos são compartilhados pela contagem de referências
// de Body; como não há operação que altere uma data, o compartilhamento é invisível.
class DataBody : public Body {
public:
    /** Construtor padrão (usado pelo Handle<DataBody>). Saída: data nula (0/0/0). */
    DataBody();
    /** Construtor com valores. Entradas: ano, mês e dia. Saída: corpo com esses valores. */
    DataBody(int ano, int mes, int dia);
    /** Destrutor. Entradas: nenhuma. Saída: nenhuma. */
    virtual ~DataBody();

    int year() const;
    int month() const;
    int day() const;
    bool valid() const;
    bool isNull() const;
    int key() const;
    long toDays() const;
    std::string toString() const;

    bool operator==(const DataBody& outra) const;
    bool operator!=(const DataBody& outra) const;
    bool operator<(const DataBody& outra) const;
    bool operator<=(const DataBody& outra) const;

private:
    DataBody(const DataBody&);             // cópia proibida (o handle compartilha o corpo)
    DataBody& operator=(const DataBody&);  // atribuição proibida

    int ano_;
    int mes_;
    int dia_;
};

// Data do calendário (dia, mês, ano). Data() é a "data nula", usada nos filtros
// para indicar "sem limite". Também concentra as conversões de horário (HH:MM)
// e de instantes (time_t, em segundos), usados nos prazos e no tempo de resolução.
// HANDLE do idioma Handle-Body (template Handle<T>): a cópia compartilha o corpo DataBody.
class Data : public Handle<DataBody> {
public:
    // ---------------- forma canônica ----------------

    /** Construtor padrão. Entradas: nenhuma. Saída: data nula (0/0/0). */
    Data();

    /**
     * Construtor com valores.
     * Entradas: ano (ex.: 2026), mes (1 a 12) e dia (1 a 31).
     * Saída: data com esses valores (não valida; use valid()).
     */
    Data(int ano, int mes, int dia);

    /** Construtor de cópia. Entrada: outra data. Saída: data que compartilha o corpo da outra (valor imutável, equivale a uma cópia independente). */
    Data(const Data& outra);

    /** Atribuição. Entrada: outra data. Saída: referência a esta data, agora igual à outra. */
    Data& operator=(const Data& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (libera o corpo quando for a última referência). */
    virtual ~Data();

    // ---------------- consultas ----------------

    /** Entradas: nenhuma. Saída: ano. */
    int year() const;
    /** Entradas: nenhuma. Saída: mês (1 a 12). */
    int month() const;
    /** Entradas: nenhuma. Saída: dia do mês. */
    int day() const;

    /**
     * Verifica se a data existe no calendário.
     * Entradas: nenhuma.
     * Saída: true se ano está entre 1900 e 2999, mês entre 1 e 12 e o dia existe no mês
     *        (considera ano bissexto).
     */
    bool valid() const;

    /** Entradas: nenhuma. Saída: true se for a data nula Data(). */
    bool isNull() const;

    /** Entradas: nenhuma. Saída: número AAAAMMDD, usado para comparar datas. */
    int key() const;

    /** Entradas: nenhuma. Saída: quantidade de dias desde 01/01/1970. */
    long toDays() const;

    /** Entradas: nenhuma. Saída: texto no formato dd/mm/aaaa. */
    std::string toString() const;

    // ---------------- comparações ----------------
    // Entrada: outra data. Saída: resultado da comparação pela chave AAAAMMDD.
    bool operator==(const Data& outra) const;
    bool operator!=(const Data& outra) const;
    bool operator<(const Data& outra) const;
    bool operator<=(const Data& outra) const;

    // ---------------- utilitários (estáticos) ----------------

    /** Entradas: nenhuma. Saída: data de hoje (relógio local). */
    static Data today();

    /** Entradas: ano e mês. Saída: número de dias do mês (0 se o mês for inválido). */
    static int daysInMonth(int ano, int mes);

    /** Entrada: texto "HH:MM". Saída: true se for um horário entre 00:00 e 23:59. */
    static bool validTime(const std::string& hhmm);

    /** Entrada: texto "HH:MM". Saída: minutos desde 00:00, ou -1 se inválido. */
    static int timeToMinutes(const std::string& hhmm);

    /**
     * Converte data + horário em instante.
     * Entradas: data e horário "HH:MM".
     * Saída: segundos desde 01/01/1970 00:00 (relógio local), ou -1 se data ou horário
     *        forem inválidos.
     */
    static std::time_t timestamp(const Data& data, const std::string& hhmm);

    /** Entradas: nenhuma. Saída: instante atual em segundos, na mesma escala de timestamp(). */
    static std::time_t now();
};

#endif
