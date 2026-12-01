#ifndef URBANFIX_DATA_H
#define URBANFIX_DATA_H

#include <ctime>
#include <string>

// Data do calendário (dia, mês, ano). Data() é a "data nula", usada nos filtros
// para indicar "sem limite". Também concentra as conversões de horário (HH:MM)
// e de instantes (time_t, em segundos), usados nos prazos e no tempo de resolução.
class Data {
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

    /** Construtor de cópia. Entrada: outra data. Saída: cópia independente (profunda). */
    Data(const Data& outra);

    /** Atribuição. Entrada: outra data. Saída: referência a esta data, agora igual à outra. */
    Data& operator=(const Data& outra);

    /** Destrutor. Entradas: nenhuma. Saída: nenhuma (não há recursos alocados). */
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

private:
    int ano_;
    int mes_;
    int dia_;
};

#endif
