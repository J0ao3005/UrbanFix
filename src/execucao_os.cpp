#include "execucao_os.h"

// Construtor (padrão quando chamado sem argumentos).
ExecucaoOS::ExecucaoOS(int idOcorrencia, const std::string& situacao,
                       const std::string& fotoComprovacao, const Data& data,
                       const std::string& horario)
    : idOcorrencia_(idOcorrencia), situacao_(situacao), foto_(fotoComprovacao), data_(data),
      horario_(horario), idEquipe_(0), recordedAt_(0) {}

// Construtor de cópia (profunda).
ExecucaoOS::ExecucaoOS(const ExecucaoOS& outra)
    : idOcorrencia_(outra.idOcorrencia_), situacao_(outra.situacao_), foto_(outra.foto_),
      data_(outra.data_), horario_(outra.horario_), idEquipe_(outra.idEquipe_),
      recordedAt_(outra.recordedAt_) {}

// Atribuição com proteção contra auto-atribuição.
ExecucaoOS& ExecucaoOS::operator=(const ExecucaoOS& outra) {
    if (this != &outra) {
        idOcorrencia_ = outra.idOcorrencia_;
        situacao_ = outra.situacao_;
        foto_ = outra.foto_;
        data_ = outra.data_;
        horario_ = outra.horario_;
        idEquipe_ = outra.idEquipe_;
        recordedAt_ = outra.recordedAt_;
    }
    return *this;
}

// Destrutor: nada a liberar.
ExecucaoOS::~ExecucaoOS() {}

int ExecucaoOS::occurrenceId() const { return idOcorrencia_; }
std::string ExecucaoOS::status() const { return situacao_; }
std::string ExecucaoOS::proofPhoto() const { return foto_; }
Data ExecucaoOS::date() const { return data_; }
std::string ExecucaoOS::time() const { return horario_; }
int ExecucaoOS::teamId() const { return idEquipe_; }
std::time_t ExecucaoOS::recordedAt() const { return recordedAt_; }

// Guarda a equipe e o instante do registro.
void ExecucaoOS::attach(int idEquipe, std::time_t quando) {
    idEquipe_ = idEquipe;
    recordedAt_ = quando;
}
