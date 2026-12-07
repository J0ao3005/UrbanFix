#include "dados_ocorrencia.h"

// Construtor padrão: dados vazios.
DadosOcorrencia::DadosOcorrencia()
    : titulo_(), horario_(), local_(), foto_(), categoria_(), porte_(), data_(), idEquipe_(0) {}

// Construtor com os dados informados pelo Cidadão.
DadosOcorrencia::DadosOcorrencia(const std::string& titulo, const Data& data,
                                 const std::string& horario, const std::string& local,
                                 const std::string& foto, const std::string& categoria,
                                 const std::string& porte, int idEquipe)
    : titulo_(titulo), horario_(horario), local_(local), foto_(foto), categoria_(categoria),
      porte_(porte), data_(data), idEquipe_(idEquipe) {}

// Construtor de cópia (profunda).
DadosOcorrencia::DadosOcorrencia(const DadosOcorrencia& outro)
    : titulo_(outro.titulo_), horario_(outro.horario_), local_(outro.local_), foto_(outro.foto_),
      categoria_(outro.categoria_), porte_(outro.porte_), data_(outro.data_),
      idEquipe_(outro.idEquipe_) {}

// Atribuição com proteção contra auto-atribuição.
DadosOcorrencia& DadosOcorrencia::operator=(const DadosOcorrencia& outro) {
    if (this != &outro) {
        titulo_ = outro.titulo_;
        horario_ = outro.horario_;
        local_ = outro.local_;
        foto_ = outro.foto_;
        categoria_ = outro.categoria_;
        porte_ = outro.porte_;
        data_ = outro.data_;
        idEquipe_ = outro.idEquipe_;
    }
    return *this;
}

// Destrutor: nada a liberar.
DadosOcorrencia::~DadosOcorrencia() {}

std::string DadosOcorrencia::title() const { return titulo_; }
Data DadosOcorrencia::date() const { return data_; }
std::string DadosOcorrencia::startTime() const { return horario_; }
std::string DadosOcorrencia::place() const { return local_; }
std::string DadosOcorrencia::photo() const { return foto_; }
std::string DadosOcorrencia::category() const { return categoria_; }
std::string DadosOcorrencia::weight() const { return porte_; }
int DadosOcorrencia::teamId() const { return idEquipe_; }

bool DadosOcorrencia::validStartTime() const { return Data::validTime(horario_); }

// Prazo = instante de abertura (data + horário) + sla horas.
bool DadosOcorrencia::limitTime(int sla, std::time_t& limite) const {
    std::time_t abertura = Data::timestamp(data_, horario_);
    if (abertura < 0 || sla < 0) return false;
    limite = abertura + static_cast<std::time_t>(sla) * 3600;
    return true;
}
