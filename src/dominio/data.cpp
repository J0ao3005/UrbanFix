#include "data.h"

#include <cstdio>

// ------------------------------------------------------------------ corpo (DataBody)

// Construtor padrão: data nula.
DataBody::DataBody() : ano_(0), mes_(0), dia_(0) {}

// Construtor com ano, mês e dia.
DataBody::DataBody(int ano, int mes, int dia) : ano_(ano), mes_(mes), dia_(dia) {}

// Destrutor: nada a liberar.
DataBody::~DataBody() {}

int DataBody::year() const { return ano_; }
int DataBody::month() const { return mes_; }
int DataBody::day() const { return dia_; }

// Data existente no calendário e dentro da faixa suportada.
bool DataBody::valid() const {
    if (ano_ < 1900 || ano_ > 2999) return false;
    if (mes_ < 1 || mes_ > 12) return false;
    return dia_ >= 1 && dia_ <= Data::daysInMonth(ano_, mes_);
}

bool DataBody::isNull() const { return ano_ == 0 && mes_ == 0 && dia_ == 0; }

int DataBody::key() const { return ano_ * 10000 + mes_ * 100 + dia_; }

// Dias desde 01/01/1970 pelo algoritmo "days from civil" (calendário gregoriano).
long DataBody::toDays() const {
    long y = ano_ - (mes_ <= 2 ? 1 : 0);
    long era = (y >= 0 ? y : y - 399) / 400;
    long yoe = y - era * 400;
    long mp = mes_ + (mes_ > 2 ? -3 : 9);
    long doy = (153 * mp + 2) / 5 + dia_ - 1;
    long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

// Texto dd/mm/aaaa.
std::string DataBody::toString() const {
    char buf[16];
    std::sprintf(buf, "%02d/%02d/%04d", dia_, mes_, ano_);
    return std::string(buf);
}

bool DataBody::operator==(const DataBody& outra) const { return key() == outra.key(); }
bool DataBody::operator!=(const DataBody& outra) const { return key() != outra.key(); }
bool DataBody::operator<(const DataBody& outra) const { return key() < outra.key(); }
bool DataBody::operator<=(const DataBody& outra) const { return key() <= outra.key(); }

// ------------------------------------------------------------------ handle (Data)

// Construtor padrão: o Handle<DataBody> cria o corpo padrão (data nula).
Data::Data() : Handle<DataBody>() {}

// Construtor com ano, mês e dia: troca o corpo padrão pelo corpo com os valores.
Data::Data(int ano, int mes, int dia) : Handle<DataBody>() {
    trocarCorpo(pImpl_, new DataBody(ano, mes, dia));
}

// Construtor de cópia: o Handle<DataBody> compartilha o corpo e conta mais uma referência.
Data::Data(const Data& outra) : Handle<DataBody>(outra) {}

// Atribuição: o Handle<DataBody> troca o corpo com a contagem de referências correta.
Data& Data::operator=(const Data& outra) {
    Handle<DataBody>::operator=(outra);
    return *this;
}

// Destrutor: o Handle<DataBody> solta a referência (o corpo some com a última).
Data::~Data() {}

int Data::year() const { return pImpl_->year(); }
int Data::month() const { return pImpl_->month(); }
int Data::day() const { return pImpl_->day(); }

// Dias do mês, considerando ano bissexto em fevereiro.
int Data::daysInMonth(int ano, int mes) {
    static const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes < 1 || mes > 12) return 0;
    if (mes == 2) {
        bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
        return bissexto ? 29 : 28;
    }
    return dias[mes - 1];
}

bool Data::valid() const { return pImpl_->valid(); }
bool Data::isNull() const { return pImpl_->isNull(); }
int Data::key() const { return pImpl_->key(); }
long Data::toDays() const { return pImpl_->toDays(); }
std::string Data::toString() const { return pImpl_->toString(); }

bool Data::operator==(const Data& outra) const { return *pImpl_ == *outra.pImpl_; }
bool Data::operator!=(const Data& outra) const { return *pImpl_ != *outra.pImpl_; }
bool Data::operator<(const Data& outra) const { return *pImpl_ < *outra.pImpl_; }
bool Data::operator<=(const Data& outra) const { return *pImpl_ <= *outra.pImpl_; }

// Data de hoje pelo relógio local.
Data Data::today() {
    std::time_t t = std::time(0);
    std::tm* local = std::localtime(&t);
    return Data(local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
}

// "HH:MM" -> minutos do dia; -1 se o formato ou os valores forem inválidos.
int Data::timeToMinutes(const std::string& hhmm) {
    if (hhmm.size() != 5 || hhmm[2] != ':') return -1;
    const int pos[] = {0, 1, 3, 4};
    for (int i = 0; i < 4; ++i) {
        char c = hhmm[pos[i]];
        if (c < '0' || c > '9') return -1;
    }
    int h = (hhmm[0] - '0') * 10 + (hhmm[1] - '0');
    int m = (hhmm[3] - '0') * 10 + (hhmm[4] - '0');
    if (h > 23 || m > 59) return -1;
    return h * 60 + m;
}

bool Data::validTime(const std::string& hhmm) { return timeToMinutes(hhmm) >= 0; }

// Data + horário -> segundos desde 01/01/1970 (sem fuso: mesma escala de now()).
std::time_t Data::timestamp(const Data& data, const std::string& hhmm) {
    int minutos = timeToMinutes(hhmm);
    if (!data.valid() || minutos < 0) return -1;
    return static_cast<std::time_t>(data.toDays()) * 86400 + minutos * 60;
}

// Instante atual na mesma escala de timestamp(), a partir do relógio local.
std::time_t Data::now() {
    std::time_t t = std::time(0);
    std::tm* local = std::localtime(&t);
    Data hoje(local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
    return static_cast<std::time_t>(hoje.toDays()) * 86400 + local->tm_hour * 3600 +
           local->tm_min * 60 + local->tm_sec;
}
