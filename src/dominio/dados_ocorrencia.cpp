#include "dados_ocorrencia.h"

// ------------------------------------------------------------------ corpo (DadosOcorrenciaBody)

// Construtor com os dados informados pelo Cidadão (padrão: dados vazios).
DadosOcorrenciaBody::DadosOcorrenciaBody(const std::string& titulo, const Data& data,
                                         const std::string& horario, const std::string& local,
                                         const std::string& foto, const std::string& categoria,
                                         const std::string& porte, int idEquipe)
    : titulo_(titulo), horario_(horario), local_(local), foto_(foto), categoria_(categoria),
      porte_(porte), data_(data), idEquipe_(idEquipe) {}

// Destrutor: nada a liberar.
DadosOcorrenciaBody::~DadosOcorrenciaBody() {}

std::string DadosOcorrenciaBody::title() const { return titulo_; }
Data DadosOcorrenciaBody::date() const { return data_; }
std::string DadosOcorrenciaBody::startTime() const { return horario_; }
std::string DadosOcorrenciaBody::place() const { return local_; }
std::string DadosOcorrenciaBody::photo() const { return foto_; }
std::string DadosOcorrenciaBody::category() const { return categoria_; }
std::string DadosOcorrenciaBody::weight() const { return porte_; }
int DadosOcorrenciaBody::teamId() const { return idEquipe_; }

bool DadosOcorrenciaBody::validStartTime() const { return Data::validTime(horario_); }

// Prazo = instante de abertura (data + horário) + sla horas.
bool DadosOcorrenciaBody::limitTime(int sla, std::time_t& limite) const {
    std::time_t abertura = Data::timestamp(data_, horario_);
    if (abertura < 0 || sla < 0) return false;
    limite = abertura + static_cast<std::time_t>(sla) * 3600;
    return true;
}

// ------------------------------------------------------------------ handle (DadosOcorrencia)

// Construtor padrão: o Handle<DadosOcorrenciaBody> cria o corpo padrão (dados vazios).
DadosOcorrencia::DadosOcorrencia() : Handle<DadosOcorrenciaBody>() {}

// Construtor com os dados informados pelo Cidadão: troca o corpo padrão pelo corpo com os valores.
DadosOcorrencia::DadosOcorrencia(const std::string& titulo, const Data& data,
                                 const std::string& horario, const std::string& local,
                                 const std::string& foto, const std::string& categoria,
                                 const std::string& porte, int idEquipe)
    : Handle<DadosOcorrenciaBody>() {
    trocarCorpo(pImpl_, new DadosOcorrenciaBody(titulo, data, horario, local, foto, categoria,
                                                porte, idEquipe));
}

// Construtor de cópia: compartilha o corpo (mais uma referência).
DadosOcorrencia::DadosOcorrencia(const DadosOcorrencia& outro)
    : Handle<DadosOcorrenciaBody>(outro) {}

// Atribuição: o Handle<DadosOcorrenciaBody> cuida da contagem de referências e da auto-atribuição.
DadosOcorrencia& DadosOcorrencia::operator=(const DadosOcorrencia& outro) {
    Handle<DadosOcorrenciaBody>::operator=(outro);
    return *this;
}

// Destrutor: o Handle<DadosOcorrenciaBody> solta a referência.
DadosOcorrencia::~DadosOcorrencia() {}

std::string DadosOcorrencia::title() const { return pImpl_->title(); }
Data DadosOcorrencia::date() const { return pImpl_->date(); }
std::string DadosOcorrencia::startTime() const { return pImpl_->startTime(); }
std::string DadosOcorrencia::place() const { return pImpl_->place(); }
std::string DadosOcorrencia::photo() const { return pImpl_->photo(); }
std::string DadosOcorrencia::category() const { return pImpl_->category(); }
std::string DadosOcorrencia::weight() const { return pImpl_->weight(); }
int DadosOcorrencia::teamId() const { return pImpl_->teamId(); }

bool DadosOcorrencia::validStartTime() const { return pImpl_->validStartTime(); }

bool DadosOcorrencia::limitTime(int sla, std::time_t& limite) const {
    return pImpl_->limitTime(sla, limite);
}
